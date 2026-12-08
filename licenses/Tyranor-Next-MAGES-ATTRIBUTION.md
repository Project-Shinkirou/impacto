# Tyranor-Next-MAGES attribution

The standalone ShinkiEMU Impacto core is distributed under GPL-2.0-only.
It incorporates all 84 Impacto patches from Tyranor-Next-MAGES at
`e188229458df2cc718998aa3862732002bde3a25`. The source lock identifies
CommitteeOfZero/impacto commit `a4288b61cea6ecdd2ecd83d5124c9a25659167fc`
as their base. [Tyranor-Next-MAGES source](https://github.com/SIRENA-Core/Tyranor-Next-MAGES/tree/e188229458df2cc718998aa3862732002bde3a25/engine/impacto)

Weiss-UltimateSavior explicitly authorized GPL-2.0 use of the remaining
components whose license was unspecified. [Authorization in issue #13](https://github.com/SIRENA-Core/Tyranor-Next-MAGES/issues/13#issuecomment-7477990901)

The distribution preserves the upstream Impacto ISC notice and the
LGPL-2.1-or-later notice for the libbink2 decoder incorporated by patch
0051. The decoder's corresponding source and license are in
`vendor/libbink2/`. The core package includes its license under
`licenses/impacto/libbink2/LICENSE`. See the accompanying
`THIRDPARTY.md` for corresponding source and relinking instructions.
