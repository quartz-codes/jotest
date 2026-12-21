import os
import pathlib
import re
import shlex
import subprocess

SYS = re.compile(r"^\s*#\s*include\s*<([^>]+)>")
LOC = re.compile(r'^\s*#\s*include\s*"([^"]+)"')


def amalgamate(entry, out):
    seen, sys_inc, body = set(), [], []

    def walk(p):
        p = p.resolve()
        if p in seen:
            return
        seen.add(p)
        for line in p.read_text(encoding="utf-8").splitlines():
            if SYS.match(line):
                if line.strip() not in sys_inc:
                    sys_inc.append(line.strip())  # 시스템 헤더는 맨 위로 모음
            elif m := LOC.match(line):
                # walk(p.parent / m.group(1))        # 로컬 헤더는 그 자리에서 펼침
                walk(pathlib.Path(entry).parent / m.group(1))
            elif line.strip() == "#pragma once":
                continue
            else:
                body.append(line)

    walk(pathlib.Path(entry))
    pathlib.Path(out).write_text(
        "#pragma once\n" + "\n".join(sys_inc) + "\n" + "\n".join(body) + "\n",
        encoding="utf-8",
    )


def build() -> None:
    clangpp = os.environ.get("CLANGPP_PATH")
    if not clangpp:
        raise SystemExit("Set the CLANGPP_PATH environment variable before building.")

    flags = shlex.shlex(os.environ.get("CLANGPP_ADDITIONAL_FLAGS", ""), posix=True)
    flags.whitespace_split = True
    flags.commenters = ""
    if os.name == "nt":
        flags.escape = ""  # Keep backslashes in Windows paths.
    additional_flags = list(flags)

    root = pathlib.Path(__file__).resolve().parents[2]
    examples = root / "src" / "examples"
    gen = root / "gen"
    gen.mkdir(exist_ok=True)
    amalgamate(root / "src" / "headers" / "testlib.h", gen / "testlib.h")

    for source in sorted(examples.rglob("*.cpp")):
        output = gen / source.relative_to(examples).with_suffix(".wasm")
        output.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(
            [
                clangpp,
                "--target=wasm32-wasip1",
                *additional_flags,
                "-fwasm-exceptions",
                "-mllvm",
                "-wasm-use-legacy-eh=false",
                "-O3",
                "-I",
                str(gen),
                str(source),
                "-lunwind",
                "-o",
                str(output),
            ],
            cwd=root,
            check=True,
        )
