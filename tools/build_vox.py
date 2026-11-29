#!/usr/bin/env python3
"""Download and build the currently implemented Vox Engine on Windows 10/11 x64."""

from __future__ import annotations

import os
import shutil
import subprocess
import urllib.request
import zipfile
from pathlib import Path, PurePosixPath

OWNER = "nikitasadoviy-wq"
REPOSITORY = "Vox-Engine"
BRANCH = "develop"
ARCHIVE_URL = (
    f"https://codeload.github.com/{OWNER}/{REPOSITORY}/zip/refs/heads/{BRANCH}"
)


def stop(message: str, code: int = 1) -> None:
    print(f"\nERROR: {message}")
    raise SystemExit(code)


def find_vsdevcmd() -> Path:
    roots = [
        Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")),
        Path(os.environ.get("ProgramFiles", r"C:\Program Files")),
    ]
    for root in roots:
        vswhere = root / "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
        if not vswhere.is_file():
            continue
        result = subprocess.run(
            [
                str(vswhere), "-latest", "-products", "*",
                "-requires", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                "-property", "installationPath",
            ],
            capture_output=True, text=True, check=False,
        )
        install = result.stdout.strip()
        if install:
            candidate = Path(install) / "Common7" / "Tools" / "VsDevCmd.bat"
            if candidate.is_file():
                return candidate
    stop(
        "MSVC x64 was not found. Install Visual Studio 2022 or Build Tools "
        "with the 'Desktop development with C++' workload."
    )


def require_tools() -> tuple[str, str, Path]:
    if os.name != "nt":
        stop("This builder currently supports Windows 10/11 x64 only.")
    cmake = shutil.which("cmake")
    ninja = shutil.which("ninja")
    if not cmake:
        stop("CMake 3.25+ is required. Install CMake and add it to PATH.")
    if not ninja:
        stop("Ninja is required. Install Ninja and add it to PATH.")
    version = subprocess.run(
        [cmake, "--version"], capture_output=True, text=True, check=True
    ).stdout.splitlines()[0]
    print(f"Found {version}")
    return cmake, ninja, find_vsdevcmd()


def download_source(destination: Path) -> Path:
    destination.mkdir(parents=True, exist_ok=True)
    archive_path = destination / "vox-source.zip"
    print(f"\nDownloading {OWNER}/{REPOSITORY} ({BRANCH})...")
    request = urllib.request.Request(
        ARCHIVE_URL, headers={"User-Agent": "VoxEngine-BuildTool/1.0"}
    )
    try:
        with urllib.request.urlopen(request, timeout=60) as response:
            with archive_path.open("wb") as output:
                shutil.copyfileobj(response, output)
    except Exception as error:
        stop(f"Could not download the GitHub source archive: {error}")

    source_dir = destination / "Vox-Engine"
    if source_dir.exists():
        archive_path.unlink(missing_ok=True)
        print(f"Using existing source checkout: {source_dir}")
        return source_dir

    print("Extracting source...")
    try:
        with zipfile.ZipFile(archive_path) as archive:
            for member in archive.infolist():
                member_path = PurePosixPath(member.filename)
                if member_path.is_absolute() or ".." in member_path.parts:
                    stop("The downloaded archive contains an unsafe path.")
            archive.extractall(destination)
    except (OSError, zipfile.BadZipFile) as error:
        stop(f"Could not extract the source archive: {error}")

    archive_path.unlink(missing_ok=True)
    extracted = destination / f"{REPOSITORY}-{BRANCH}"
    if not extracted.is_dir():
        stop("The source archive did not contain the expected repository folder.")
    extracted.rename(source_dir)
    return source_dir


def build(source_dir: Path, cmake: str, vsdevcmd: Path) -> None:
    # Execute the batch file directly. Avoid a nested "call \"path\"" command
    # string, which cmd.exe can misparse when paths contain spaces.
    batch_file = source_dir / "_vox_build_env.cmd"
    batch_contents = (
        "@echo off\r\n"
        f'call "{vsdevcmd}" -arch=x64 -host_arch=x64\r\n'
        "if errorlevel 1 exit /b %errorlevel%\r\n"
        f'"{cmake}" --preset windows-msvc-debug -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl\r\n'
        "if errorlevel 1 exit /b %errorlevel%\r\n"
        f'"{cmake}" --build --preset debug --parallel\r\n'
        "exit /b %errorlevel%\r\n"
    )
    batch_file.write_text(batch_contents, encoding="utf-8")

    print("\nConfiguring and building Vox Engine + Sandbox...")
    try:
        subprocess.run(
            ["cmd.exe", "/d", "/c", f'"{batch_file}"'],
            cwd=source_dir,
            check=True,
        )
    finally:
        batch_file.unlink(missing_ok=True)


def main() -> None:
    print("=" * 58)
    print("                 VOX ENGINE BUILD TOOL")
    print("=" * 58)
    print("Target: current engine modules + Sandbox")
    print("Branch:", BRANCH)
    print("Qt / Vox IDE is not required for this engine-only build.\n")

    print("[1/3] Checking build tools...")
    cmake, _ninja, vsdevcmd = require_tools()
    output_dir = Path(__file__).resolve().parent
    print("[2/3] Preparing source...")
    source_dir = download_source(output_dir)
    print("[3/3] Building engine...")
    build(source_dir, cmake, vsdevcmd)

    build_dir = source_dir / "out" / "build" / "windows-msvc-debug"
    executables = sorted(
        p for p in build_dir.rglob("*.exe")
        if "CMakeFiles" not in p.parts and p.is_file()
    )
    print("\n" + "=" * 58)
    print("BUILD COMPLETED")
    print("=" * 58)
    if not executables:
        print(f"No executable was found. Inspect: {build_dir}")
        return

    for exe in executables:
        print("Found:", exe.relative_to(source_dir))

    sandbox = next(
        (p for p in executables if "sandbox" in p.stem.lower()), None
    )
    if sandbox:
        answer = input(f"\nRun {sandbox.name} now? [y/N]: ").strip().lower()
        if answer in {"y", "yes"}:
            subprocess.Popen([str(sandbox)], cwd=sandbox.parent)
    else:
        print("\nNo Sandbox executable target was produced by this revision.")


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        stop(f"Build command failed with exit code {error.returncode}.", error.returncode)
    except KeyboardInterrupt:
        stop("Cancelled by user.", 130)
