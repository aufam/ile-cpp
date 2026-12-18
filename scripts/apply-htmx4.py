#!/usr/bin/env python3

import sys
from bs4 import BeautifulSoup

soup = BeautifulSoup(sys.stdin.read(), "html.parser")

for partial in soup.select("hx-partial[id]"):
    target = soup.find(id=partial["id"], recursive=True)

    if target is None or target is partial:
        continue

    target.clear()

    for child in list(partial.contents):
        target.append(child)

    partial.decompose()

sys.stdout.write(str(soup))
