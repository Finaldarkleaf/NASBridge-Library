"""Check or refresh NASBridge Library release metadata locally; never publishes."""
import argparse
import json
from pathlib import Path
import re


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="refresh nasbridge.json from VERSION")
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    catalog_path = root / "nasbridge.json"
    version = (root / "VERSION").read_text(encoding="utf-8").strip()
    if not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version):
        parser.error("VERSION must be a stable release number such as 0.10.0")
    with catalog_path.open(encoding="utf-8") as file:
        catalog = json.load(file)
    matches = [item for item in catalog["payloads"] if item.get("id") == "nasbridge-plus"]
    if len(matches) != 1:
        parser.error("nasbridge.json must contain exactly one nasbridge-plus entry")
    item = matches[0]
    filename = f"NASBridge-Library-{version}.elf"
    data = {
        "version": version,
        "filename": filename,
        "url": (
            "https://github.com/Finaldarkleaf/NASBridge-Library/releases/download/"
            f"v{version}/{filename}"
        ),
    }
    if args.write:
        updated = {**item, **data}
        if updated != item:
            item.update(data)
            with catalog_path.open("w", encoding="utf-8", newline="\n") as file:
                file.write(json.dumps(catalog, indent=2, ensure_ascii=False) + "\n")
    elif any(item.get(key) != value for key, value in data.items()):
        parser.error("nasbridge.json differs from VERSION; run tools/check_catalog.py --write")
    print(f"Catalog metadata matches VERSION ({version}).")


if __name__ == "__main__":
    main()
