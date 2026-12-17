#!/usr/bin/env python3
"""Audit the legacy Visual Studio project for macOS porting work.

This script is read-only. It does not modify source files or project files.
"""
from __future__ import annotations

import argparse
import re
import sys
import xml.etree.ElementTree as ET
from collections import Counter, defaultdict
from pathlib import Path

SOURCE_EXTS = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".inl"}
SKIP_PARTS = {".git", "bin", "obj", "debug", "release", "boost_1_53_0"}
PATTERNS = {
    "Windows headers / Win32": re.compile(r"#\s*include\s*[<\"](?:windows\.h|tchar\.h|process\.h|io\.h|direct\.h)[>\"]|\b(?:HWND|HINSTANCE|WPARAM|LPARAM|DWORD|HANDLE|CRITICAL_SECTION)\b", re.I),
    "Direct3D / DXGI": re.compile(r"\b(?:ID3D\w*|IDXGI\w*|D3D\d\w*|DXGI_\w+|D3D\w+Create\w*)\b|[<\"](?:d3d9|d3d10|d3d11|dxgi|d3dcompiler)\.h[>\"]", re.I),
    "Win32 window / message loop": re.compile(r"\b(?:WinMain|_tWinMain|WndProc|CreateWindow(?:Ex)?|RegisterClassEx|PeekMessage|DispatchMessage|DefWindowProc|ShowWindow|DestroyWindow)\b", re.I),
    "Windows threading / synchronisation": re.compile(r"\b(?:CreateThread|_beginthreadex|WaitForSingleObject|InitializeCriticalSection|EnterCriticalSection|LeaveCriticalSection|Interlocked\w+)\b", re.I),
    "Windows networking": re.compile(r"\b(?:WSAStartup|WSASocket|WSARecv|WSASend|closesocket|SOCKET|WSAE\w+)\b|#\s*include\s*[<\"](?:winsock|ws2tcpip)\.h[>\"]", re.I),
    "Windows input": re.compile(r"\b(?:XInputGetState|XInputSetState|GetAsyncKeyState|GetKeyboardState)\b|#\s*include\s*[<\"]xinput\.h[>\"]", re.I),
    "Windows audio": re.compile(r"\b(?:DirectSound|IDirectSound\w*|XAudio2|IXAudio2)\b|#\s*include\s*[<\"](?:dsound|xaudio2)\.h[>\"]", re.I),
    "Windows time / diagnostics": re.compile(r"\b(?:QueryPerformanceCounter|QueryPerformanceFrequency|GetTickCount|OutputDebugString\w*|PIXBeginNamedEvent)\b", re.I),
    "Console SDK references": re.compile(r"#\s*include\s*[<\"](?:xtl|xdk|xboxmath|scebase|cell/|kernel\.h|fios2|NuiApi)\b|\b(?:XGetVideoMode|XUSER_MAX_COUNT|XINPUT_STATE|Sce[A-Z]\w*)\b", re.I),
}


def read_project(path: Path) -> dict:
    result = {"compile": [], "include": [], "libraries": [], "release_x64_dependencies": [], "release_x64_definitions": []}
    if not path.exists():
        return result
    try:
        root = ET.parse(path).getroot()
    except ET.ParseError as exc:
        raise RuntimeError(f"Could not parse {path}: {exc}") from exc
    for node in root.iter():
        tag = node.tag.split("}")[-1]
        include = node.attrib.get("Include")
        if tag == "ClCompile" and include:
            result["compile"].append(include.replace("\\", "/"))
        elif tag == "ClInclude" and include:
            result["include"].append(include.replace("\\", "/"))
        elif tag == "Library" and include:
            result["libraries"].append(include.replace("\\", "/"))
    for group in root.iter():
        if group.tag.split("}")[-1] != "ItemDefinitionGroup":
            continue
        condition = group.attrib.get("Condition", "")
        if "Release|x64" not in condition:
            continue
        for node in group.iter():
            tag = node.tag.split("}")[-1]
            if tag == "AdditionalDependencies" and node.text:
                result["release_x64_dependencies"].extend(x.strip() for x in node.text.split(";") if x.strip() and "%(" not in x)
            elif tag == "PreprocessorDefinitions" and node.text:
                result["release_x64_definitions"].extend(x.strip() for x in node.text.split(";") if x.strip() and "%(" not in x)
    return result


def should_skip(path: Path, root: Path) -> bool:
    rel = path.relative_to(root)
    return any(part.lower() in SKIP_PARTS for part in rel.parts)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path.cwd(), help="Repository root")
    parser.add_argument("--output", type=Path, default=Path("macos-port-audit.md"), help="Markdown report path")
    args = parser.parse_args()
    root = args.root.resolve()
    client_path = root / "Minecraft.Client" / "Minecraft.Client.vcxproj"
    world_path = root / "Minecraft.World" / "Minecraft.World.vcxproj"
    if not client_path.exists() or not world_path.exists():
        print("ERROR: Run this script from a MinecraftLCE-7thGen checkout containing both project files.", file=sys.stderr)
        return 2

    client = read_project(client_path)
    world = read_project(world_path)
    all_project_sources = client["compile"] + world["compile"]
    platform_counts = Counter()
    for item in all_project_sources:
        first = item.split("/", 1)[0]
        if first in {"Windows64", "Xbox", "PS3", "PSVita", "Durango", "Orbis"}:
            platform_counts[first] += 1
        else:
            platform_counts["Shared / root"] += 1

    hit_files: dict[str, list[str]] = defaultdict(list)
    scanned = 0
    for base in (root / "Minecraft.Client", root / "Minecraft.World"):
        for path in base.rglob("*"):
            if not path.is_file() or path.suffix.lower() not in SOURCE_EXTS or should_skip(path, root):
                continue
            try:
                if path.stat().st_size > 2_000_000:
                    continue
                content = path.read_text(encoding="utf-8", errors="ignore")
            except OSError:
                continue
            scanned += 1
            rel = path.relative_to(root).as_posix()
            for label, pattern in PATTERNS.items():
                if pattern.search(content):
                    hit_files[label].append(rel)

    lines = [
        "# Minecraft LCE macOS Port Audit",
        "",
        "> Generated by `tools/macos_port_audit.py`. Read-only inventory; no files were modified.",
        "",
        "## Visual Studio project inventory",
        "",
        f"- Minecraft.Client: **{len(client['compile'])}** compile entries, **{len(client['include'])}** header entries.",
        f"- Minecraft.World: **{len(world['compile'])}** compile entries, **{len(world['include'])}** header entries.",
        f"- Total project compile entries: **{len(all_project_sources)}** (some entries are mutually exclusive platform sources).",
        f"- Files scanned for platform API references: **{scanned}**.",
        "",
        "### Source path groups",
        "",
        "| Source group | Compile entries |",
        "|---|---:|",
    ]
    for group, count in sorted(platform_counts.items()):
        lines.append(f"| `{group}` | {count} |")

    lines += ["", "### Windows x64 link dependencies", ""]
    lines.extend(f"- `{dep}`" for dep in client["release_x64_dependencies"])
    if not client["release_x64_dependencies"]:
        lines.append("- No Release|x64 dependencies were extracted.")
    lines += ["", "### Windows x64 preprocessor definitions", "", ", ".join(f"`{x}`" for x in client["release_x64_definitions"]), ""]

    lines += ["## Platform API references", ""]
    for label, files in PATTERNS.items():
        matches = sorted(set(hit_files.get(label, [])))
        lines += [f"### {label} ({len(matches)} files)", ""]
        if not matches:
            lines.append("- No matches found in the scanned source set.")
        else:
            for name in matches[:100]:
                lines.append(f"- `{name}`")
            if len(matches) > 100:
                lines.append(f"- … plus {len(matches) - 100} more files.")
        lines.append("")

    lines += [
        "## Stage 1 interpretation",
        "",
        "1. The existing `MinecraftPC.sln` x64 configuration is a Windows build, not a portable desktop target.",
        "2. The Windows64 client depends on D3D11/DXGI, Windows entry/window APIs, Windows-oriented Iggy GDraw, and prebuilt Windows `.lib` files.",
        "3. Do not add the Windows `.lib` files to a macOS target. Native Apple Silicon objects must be rebuilt from source or replaced with an available macOS-compatible implementation.",
        "4. The next engine milestone is a dedicated macOS compatibility layer for shared headers/types, followed by a small `Minecraft.World` compile batch. The complete client is not expected to build in Stage 1.",
        "",
    ]
    output = args.output if args.output.is_absolute() else (root / args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {output}")
    print(f"Client compile entries: {len(client['compile'])}; World compile entries: {len(world['compile'])}; scanned files: {scanned}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
