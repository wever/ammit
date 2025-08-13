# Ammit

**Multistate Bennett Acceptance Ratio (MBAR) implementation**  
Ammit computes free energy differences using MBAR, a generalization of BAR for multiple thermodynamic states.  
Written in **C++** with a **Qt GUI** for managing datasets and visualizing convergence.

## Features
- Computes free energy differences for multiple states
- GUI to load and visualize simulation datasets
- Supports predictions for unsampled states
- Export plots and results for analysis

## Installation
Requires C++ compiler and Qt:

```bash
git clone https://github.com/yourusername/Ammit.git
cd Ammit
mkdir build && cd build
cmake ..
make
