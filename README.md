# Scintillation-Go

A Geant4-based simulation of a scintillator detector system featuring liquid xenon (LXe) as the scintillating material with a reflective cavity and photon detection array.

## Overview

This project simulates the optical properties and scintillation processes in a liquid xenon detector. The simulation includes:
- A liquid xenon (LXe) scintillator volume with realistic optical properties
- Reflective mirror surfaces surrounding the scintillator
- A 20×20 array of photon detectors
- Particle gun for gamma ray generation
- Optical photon tracking and detection
- Data output for analysis

## Features

- **Scintillation Physics**: Realistic LXe scintillation with two time constants (20 ns and 45 ns)
- **Optical Properties**: Material refractive indices, absorption lengths, and scintillation yields
- **Reflective Cavity**: 98% reflectivity mirrors on five sides of the LXe volume
- **Photon Detection**: Grid of 400 sensitive detectors tracking optical photons
- **Visualization**: OpenGL-based 3D visualization of geometry and particle tracks
- **Data Recording**: Event-by-event photon hit positions saved to ROOT files

## Prerequisites

Before building this project, ensure you have the following installed:

- **Geant4** (version 10.0 or later)
  - With OpenGL visualization support (`ui_all` and `vis_all`)
  - With optical physics support
- **CMake** (version 3.10 or later)
- **C++ compiler** with C++11 support
- **ROOT** (optional, for data analysis)

### Installing Geant4

Please refer to the [Geant4 Installation Guide](https://geant4-userdoc.web.cern.ch/UsersGuides/InstallationGuide/html/) for detailed instructions on installing Geant4 with the required components.

## Building the Project

1. Clone the repository:
```bash
git clone https://github.com/Nawanshu-Diwakar/Scintillation-Go.git
cd Scintillation-Go
```

2. Create a build directory:
```bash
mkdir build
cd build
```

3. Configure and build:
```bash
cmake ..
make
```

This will create the `lessgo` executable.

## Usage

Run the simulation:
```bash
./lessgo
```

This will:
1. Initialize the detector geometry
2. Start the OpenGL visualization window
3. Display the detector setup with:
   - Translucent cyan liquid xenon volume
   - Red detector array
   - White reflective mirrors
4. Launch the interactive UI

### Running Events

In the Geant4 UI, you can run events using commands like:
```
/run/beamOn 10
```

This will simulate 10 gamma ray events and track the resulting scintillation photons.

## Project Structure

### Main Components

- **lessgo.cc**: Main application entry point
  - Initializes run manager
  - Sets up visualization
  - Configures UI commands

- **MyConstruct.cc/hh**: Detector geometry construction
  - Defines world volume (air)
  - Creates LXe scintillator (20×20×2 cm)
  - Positions detector array (20×20 grid)
  - Implements reflective mirror surfaces

- **myphysics.cc/hh**: Physics list configuration
  - Standard electromagnetic physics
  - Optical physics (scintillation, absorption, reflection)
  - Decay physics

- **mygen.cc/hh**: Primary particle generator
  - Generates 1 MeV gamma rays
  - Initial position: (0, 0, 0.2 m)
  - Direction: along z-axis

- **myaction.cc/hh**: User action initialization
  - Sets up event and stepping actions

- **event.cc/hh**: Event action
  - Manages per-event photon counting
  - Handles data output

- **stepping.cc/hh**: Stepping action
  - Tracks optical photon creation
  - Counts scintillation photons

- **mydetect.cc/hh**: Sensitive detector
  - Records photon hits
  - Outputs hit positions
  - Saves data to ROOT ntuple

- **photoncounter.cc/hh**: Global photon counter
  - Tracks total photon production across all events

## Physics Details

### Liquid Xenon Properties

- **Density**: 3.020 g/cm³
- **Refractive Index**: 1.5 (at 7.0-7.14 eV)
- **Scintillation Yield**: 200 photons/MeV
- **Time Constants**: 
  - Fast component: 20 ns (100% yield)
  - Slow component: 45 ns (0% yield in this configuration)
- **Absorption Length**: 35 cm
- **Scintillation Spectrum**: 7.0-7.14 eV (peak at 7.07 eV)

### Detector Configuration

- **LXe Volume**: 20×20×2 cm box
- **Detector Elements**: 5×5×10 mm³ boxes (LXe material)
- **Array**: 20×20 grid = 400 detectors
- **Position**: 49 cm from origin
- **Coverage**: 20×20 cm² area

### Reflector Properties

- **Type**: Dielectric-metal
- **Model**: Unified
- **Finish**: Polished
- **Reflectivity**: 98%
- **Coverage**: Five sides (top, bottom, left, right, front)

## Output Data

The simulation produces ROOT files containing:
- Event ID
- Photon hit positions (x, y, z in mm)
- One entry per detected photon

## Visualization

The OpenGL visualization shows:
- **Cyan translucent box**: Liquid xenon scintillator
- **Red boxes**: Photon detector array
- **White surfaces**: Reflective mirrors
- **Green/Yellow tracks**: Particle trajectories
- **Coordinate axes**: Reference frame (10 cm scale)

## Customization

### Modifying the Primary Particle

Edit `mygen.cc` to change:
- Particle type (currently gamma)
- Energy (currently 1.0 MeV)
- Position and direction

### Adjusting Geometry

Edit `MyConstruct.cc` to modify:
- LXe volume dimensions
- Detector array size and spacing
- Mirror positions
- Material properties

### Physics Settings

Edit `myphysics.cc` to add or remove:
- Physics processes
- Particle types
- Energy cutoffs

## Troubleshooting

### Visualization Issues

If OpenGL doesn't work, try alternative drivers:
```cpp
UImanager->ApplyCommand("/vis/open OGLSX");  // X11 OpenGL
```

### Build Errors

Ensure `Geant4_DIR` is set correctly:
```bash
export Geant4_DIR=/path/to/geant4-install/lib/Geant4-X.Y.Z
```

## Contributing

Contributions are welcome! Please feel free to submit issues or pull requests.

## License

[Add license information here]

## Author

Nawanshu Diwakar

## Acknowledgments

This simulation is built using the Geant4 toolkit developed by CERN and the international Geant4 collaboration.
