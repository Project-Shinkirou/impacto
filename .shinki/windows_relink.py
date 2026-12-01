"""Check LZX replacement in an isolated Windows CI producer worktree."""

import ctypes
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys

MARKER = "shinki_relink_lzx_marker"
MARKER_VALUE = 0x4C5A5833
FFMPEG_LIBS = {"avcodec", "avformat", "avutil", "swresample", "swscale"}


def sha256(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def probe_replacement(core, expected_dir, replacement):
    marker = getattr(core, MARKER, None)
    if (marker is not None) != replacement:
        raise RuntimeError("unexpected libmspack replacement marker state")
    if marker is not None:
        marker.restype = ctypes.c_uint
        if marker() != MARKER_VALUE:
            raise RuntimeError("wrong libmspack replacement marker value")

    kernel = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel.GetModuleHandleW.argtypes = [ctypes.c_wchar_p]
    kernel.GetModuleHandleW.restype = ctypes.c_void_p
    kernel.GetModuleFileNameW.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_uint]
    kernel.GetModuleFileNameW.restype = ctypes.c_uint
    runtime = {}
    config = None
    for dll in sorted(expected_dir.glob("*.dll")):
        name = re.fullmatch(r"([a-z]+)-[0-9]+\.dll", dll.name)
        if not name or (component := name[1]) not in FFMPEG_LIBS:
            continue
        handle = kernel.GetModuleHandleW(dll.name)
        if not handle:
            continue
        buffer = ctypes.create_unicode_buffer(32768)
        length = kernel.GetModuleFileNameW(handle, buffer, len(buffer))
        if not 0 < length < len(buffer) or not Path(buffer.value).samefile(dll):
            raise RuntimeError(f"loaded FFmpeg dependency is not {dll}: {buffer.value}")
        runtime[component] = {"name": dll.name, "sha256": sha256(dll)}
        if component == "avcodec":
            codec = ctypes.CDLL(str(dll), handle=handle)
            codec.avcodec_configuration.restype = ctypes.c_char_p
            codec.avcodec_license.restype = ctypes.c_char_p
            config = codec.avcodec_configuration().decode()
            license_name = codec.avcodec_license().decode()
            if license_name != "LGPL version 2.1 or later":
                raise RuntimeError(f"unexpected FFmpeg license: {license_name}")
    if not (FFMPEG_LIBS - {"swscale"}) <= runtime.keys() or config is None:
        raise RuntimeError(f"incomplete loaded FFmpeg closure: {sorted(runtime)}")
    options = config.split()
    if not {"--enable-libdav1d", "--enable-zlib"} <= set(options) or any(
        flag in options for flag in ("--enable-gpl", "--enable-nonfree", "--enable-version3")
    ):
        raise RuntimeError(f"unexpected FFmpeg options: {config}")
    return {"runtime": runtime, "configuration": config}


def link_inputs(ninja, native, library, env):
    # Direct Ninja link dependencies include objects and archive/import inputs,
    # but not system libraries selected by MSVC or order-only dependencies.
    graph = subprocess.check_output(
        [ninja, "-t", "query", library], cwd=native, env=env, text=True,
    )
    _, inputs = graph.split("\n  input:", 1)
    inputs, _ = inputs.split("\n  outputs:", 1)
    paths = {
        (native / line.removeprefix("| ")).resolve()
        for item in inputs.splitlines()[1:]
        if (line := item.strip()) and not line.startswith("|| ")
    }
    archive = native / "mspack.lib"
    if archive not in paths or not FFMPEG_LIBS <= {p.stem for p in paths if p.suffix == ".lib"}:
        raise RuntimeError(f"missing libmspack or FFmpeg link inputs for {library}")
    return {str(path): sha256(path) for path in sorted(paths)}


def verify(source, library, out, env, hook):
    native = library.parent.parent.resolve()
    expected = library.parent.resolve()
    cache = dict(
        match.groups()
        for line in (native / "CMakeCache.txt").read_text(encoding="utf-8").splitlines()
        if (match := re.fullmatch(r"(CMAKE_MAKE_PROGRAM|CMAKE_HOME_DIRECTORY|CMAKE_GENERATOR):[^=]+=(.+)", line))
    )
    if cache["CMAKE_GENERATOR"] != "Ninja" or not Path(cache["CMAKE_HOME_DIRECTORY"]).samefile(source):
        raise RuntimeError("Windows relink requires the selected producer's Ninja build")
    ninja = Path(cache["CMAKE_MAKE_PROGRAM"])
    scratch = out / "windows-relink"
    scratch.mkdir()

    def probe(dll, variant):
        return json.loads(subprocess.check_output([
            sys.executable, "-B", hook, "--probe-windows-relink", variant,
            dll, expected,
        ], env=env, text=True))

    baseline = probe(library, "baseline")
    base_digest = sha256(library)
    before = link_inputs(ninja, native, library.name, env)
    # Rebuild only the changed C object, its archive, and the shared target.
    # The install directory remains the untouched baseline and runtime provider.
    decoder = source / "vendor/mspack/lzxd.c"
    original = decoder.read_bytes()
    marker = f"\n__declspec(dllexport) unsigned {MARKER}(void) {{ return 0x{MARKER_VALUE:X}U; }}\n"
    try:
        with decoder.open("ab") as stream:
            stream.write(marker.encode("ascii"))
        subprocess.run([ninja, "-j", "4", "-d", "keeprsp", "-v", library.name],
                       cwd=native, env=env, check=True)
        after = link_inputs(ninja, native, library.name, env)
        changed = {path for path in before.keys() | after.keys() if before.get(path) != after.get(path)}
        if changed != {str(native / "mspack.lib")}:
            raise RuntimeError(f"unexpected changed link inputs: {sorted(changed)}")
        replacement = scratch / library.name
        shutil.copy2(native / library.name, replacement)
        if sha256(library) != base_digest or probe(replacement, "replacement") != baseline:
            raise RuntimeError("baseline core or FFmpeg closure changed during libmspack relink")
    finally:
        decoder.write_bytes(original)
    evidence = {
        "baseline_sha256": base_digest,
        "relinked_sha256": sha256(replacement),
        "direct_inputs": before,
        "replacement_mspack_sha256": after[str(native / "mspack.lib")],
        "ffmpeg": baseline,
    }
    (scratch / "proof.json").write_text(json.dumps(evidence, indent=2) + "\n", encoding="utf-8")
    print(f"Verified Windows ABI v3 with replacement libmspack ({len(before)} direct link inputs)")
    print(f"libmspack SHA-256: {before[str(native / 'mspack.lib')]} -> {evidence['replacement_mspack_sha256']}")
    print("Unchanged FFmpeg import libraries:", json.dumps({
        path: digest for path, digest in before.items()
        if Path(path).suffix == ".lib" and Path(path).stem in FFMPEG_LIBS
    }))
    print(f"Core SHA-256: {base_digest} -> {evidence['relinked_sha256']}")
    print("Unchanged loaded FFmpeg runtime:", json.dumps(baseline))
