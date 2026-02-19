# Build Instructions for Deep Violet Cyber Tunnel

### 1. Install Dependencies
On a KDE Plasma system, install the required development headers using your package manager.

# Debian / Ubuntu / KDE Neon
sudo apt update
sudo apt install build-essential cmake extra-cmake-modules qtbase5-dev qtdeclarative5-dev libpipewire-0.3-dev libkissfft-dev

### 2. Build the Extension and Demo
The project can be built as a QML extension plugin for Plasma or as a standalone demo application:

mkdir build && cd build
cmake ..
make

# This will produce:
# - libdeepviolet_extension.so (Plasma plugin)
# - deepviolet_demo (Standalone application)

### 3. Usage

#### Run Standalone Demo
The demo application allows you to test the visualizer in a window without needing KDE Plasma:
./build/deepviolet_demo

#### Install as Plasma Wallpaper
Follow these steps to integrate the wallpaper into KDE Plasma:

# Install the Wallpaper Package
kpackagetool5 -t Plasma/Wallpaper -i ..

# Plugin Placement
Move the compiled libdeepviolet_extension.so to your local QML import path so that the import statement in the QML files can resolve the extension.

# Apply the Wallpaper
Right-click your desktop, select Configure Desktop and Wallpaper, and choose Deep Violet Cyber Tunnel from the list.
