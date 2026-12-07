import re, sys, pathlib

SYS = re.compile(r'^\s*#\s*include\s*<([^>]+)>')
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
                    sys_inc.append(line.strip())   # 시스템 헤더는 맨 위로 모음
            elif m := LOC.match(line):
                walk(p.parent / m.group(1))        # 로컬 헤더는 그 자리에서 펼침
            elif line.strip() == "#pragma once":
                continue
            else:
                body.append(line)

    walk(pathlib.Path(entry))
    pathlib.Path(out).write_text(
        "#pragma once\n" + "\n".join(sys_inc) + "\n" + "\n".join(body) + "\n",
        encoding="utf-8")

def build() -> None:
    amalgamate("src/headers/testlib.h", "gen/testlib.h")

