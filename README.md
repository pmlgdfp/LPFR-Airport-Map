# LPFR Airport Map

The ground of Faro airport for the Ground Radar.

**English** · [Português](README.pt.md) · [Download](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest) · [Manual in PDF](manual/LPFR-Airport-Map-Manual-EN.pdf)

![Downloads](https://img.shields.io/github/downloads/pmlgdfp/LPFR-Airport-Map/total?label=downloads)

![LPFR Airport Map](images/airport-overview.png)

## Install and use, in short

1. Download [`LPFR-Airport-Map-Quick.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map-Quick.exe), close EuroScope and double-click it. It installs everything by itself.
2. Open EuroScope.
3. Open the **Ground Radar display** screen of Faro.

There is also the normal installer, the `.zip` and the single files: see [Installation](#installation).

## Introduction

### What it is

**LPFR Airport Map** draws Faro airport in the Ground Radar plug-in, with the runway, the taxiways and their names, the holding lines, the stands, the breakaway points, the service roads and the tower.

### What it is for

- See the runway, the stands and the aircraft on the ground.
- Assign stands with the right number.
- Tell the pilot at which breakaway point the push ends.

### What you need

- EuroScope 3.2 (Windows) with the package of your vACC working.

## Installation

### What there is to download

Everything is on the project page, in [Releases](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest). Choose **one** of these files:

| File | What it is for |
|---|---|
| [`LPFR-Airport-Map-Quick.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map-Quick.exe) | Quick. Double-click it and it is done: it finds EuroScope, installs the tool and switches it on. Double-click it again to take it out. |
| [`LPFR-Airport-Map-Setup.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map-Setup.exe) | Normal. Installer where you choose the folder. |
| [`LPFR-Airport-Map.zip`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map.zip) | Everything in a folder, with this manual and the licences. |
| [`GRpluginMaps.txt`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/GRpluginMaps.txt) | The drawing of the ground. |
| [`GRpluginStands.txt`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/GRpluginStands.txt) | The stands and the aircraft sizes of each one. |
| [`Faro-Ground.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/Faro-Ground.exe) | Puts the colours and the markings of the ground of Faro in a copy of your sector file. |

### The quick way

1. Close EuroScope.
2. Double-click **LPFR-Airport-Map-Quick.exe** and accept the permission request of Windows. If Windows says “Windows protected your PC”, click **More info** and then **Run anyway**: the program does not have a paid signature.
3. When it says **Done**, open EuroScope.

> [!TIP]
> To take it out, open **LPFR-Airport-Map-Quick.exe** again and answer **Yes**. If the vACC sends a new package and the tool no longer appears, open it too: it switches the tool on again.

### The normal way and by hand

1. Close EuroScope.
2. Open **LPFR-Airport-Map-Setup.exe** and choose the folder of your LPPC package. It keeps a copy of the existing files, with `.before` at the end of the name.
3. By hand: make a copy yourself and put **GRpluginMaps.txt** and **GRpluginStands.txt** in `Plugins\GroundRadar`. Extract the zip and open **Faro-Ground.exe**. Then type `Maps_URL=.\GRpluginMaps.txt` at the top of `GRpluginSettingsLocal.txt`, in the same folder: without this line, Ground Radar gets the map of the vACC from the internet.
4. Open EuroScope with the Ground Radar screen.

### Removing

Open **LPFR-Airport-Map-Quick.exe** again and answer **Yes**: the previous map comes back.

## On the radar

### The whole airport

![The whole airport](images/airport-overview-numbered.png)

### The apron and the stands

![The apron and the stands](images/airport-apron-numbered.png)

| No. | What it is |
|---|---|
| **1** | **Breakaway points**: the circles with a number, from 1 to 18, where the push ends. They grow with the zoom. |
| **2** | Stand number. |
| **3** | Name of the taxiway. |
| **4** | Taxiway closed by NOTAM, in red. |
| **5** | Intermediate holding point, in orange. |
| **6** | Service road. |

## Step by step

### Using it

1. Open the **Ground Radar display** screen of Faro.
2. The mouse wheel zooms and pressing the wheel drags the map.

> [!NOTE]
> When the vACC updates its package, these files may be replaced by its own. Install again.

## If something goes wrong

| Problem | What to do |
|---|---|
| Windows does not let you open the file. | Right-click the file > **Properties** > tick **Unblock** > **OK**. |

If none of this helps, open an **Issue** on the project page (https://github.com/pmlgdfp/LPFR-Airport-Map/issues).

## Source code

The files are in [`Plugins/GroundRadar`](Plugins/GroundRadar). **Faro-Ground.exe** ([`src/kit.cpp`](src/kit.cpp)) reads the newest sector file of the EuroScope folder and writes a copy, `LPPC\LPFR_Ground.sct`, with the colours and the markings of Faro. The original sector file is not changed.

The installers are in [`installer`](installer) (NSIS). [`plugon.cpp`](installer/plugon.cpp) is what switches the plug-ins on in the EuroScope profiles.

## Licence

GPL-3.0: [LICENSE](LICENSE). The work of other people is in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md). For flight simulation only.
