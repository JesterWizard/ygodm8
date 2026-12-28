"""Turn screened pointer runs into a field list for convert_pointer_fields.py.

Usage: build_field_lists.py [runs]
  runs  -> shiftable-work/runs_fields.json from screen.json, taking every run of
           at least 16 words except the known non-pointer tables (listed in
           EXCLUDE_OWNERS). Other inputs are added as new subcommands.
"""
import os, sys, json, struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
WORK = os.path.join(ROOT, "shiftable-work")
# Tables that look like pointers by value but are not: a byte table whose words
# are 0x08080808, and a u16 table whose halfwords happen to read as 0x08xx.
EXCLUDE_OWNERS = {"__clz_tab", "gDeckCapacityUpperLimitForDuelistLevel"}


def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else "runs"
    if cmd != "runs":
        sys.exit("unknown subcommand: " + cmd)
    R = open(os.path.join(ROOT, "baserom.gba"), "rb").read()
    rows = json.load(open(os.path.join(WORK, "screen.json")))
    fields, used = {}, []
    for r in rows:
        if r["owner"] in EXCLUDE_OWNERS:
            continue
        if r["distinct"] < 16 and r["len"] < 16:
            continue
        used.append((hex(r["addr"]), r["len"], r["owner"]))
        for k in range(r["len"]):
            a = r["addr"] + 4 * k
            v = struct.unpack_from("<I", R, a - 0x08000000)[0]
            fields[hex(a)] = [v, f"{r['owner']}[{k}]"]
    out = os.path.join(WORK, "runs_fields.json")
    json.dump({"fields": fields}, open(out, "w"))
    print("runs:", len(used), "fields:", len(fields), "->", out)


if __name__ == "__main__":
    main()
