# IUPAC Nomenclature Software

![Version](https://img.shields.io/badge/version-v0.1.0-blue)
![Language](https://img.shields.io/badge/language-C%2B%2B-blue)
![Status](https://img.shields.io/badge/status-Under%20Development-orange)

## Overview

IUPAC Nomenclature Software is a rule-based chemical nomenclature engine written in C++ that generates systematic names of chemical compounds from their SMILES (Simplified Molecular Input Line Entry System) representations.

The project aims to translate the rules established by the International Union of Pure and Applied Chemistry (IUPAC) into computational algorithms, progressively extending support from simple hydrocarbons to increasingly complex organic compounds.

## Current Version — v0.1.0

The current version supports:

- Straight-chain alkanes
- Alkenes and polyalkenes
- Alkynes and polyalkynes
- Hydrocarbons containing both double and triple bonds
- Carbon chains containing up to 100 carbon atoms
- Multiplicative prefixes for up to 10 double bonds and 10 triple bonds
- Automatic selection of the appropriate numbering direction
- Locant comparison and systematic name construction

For detailed information about supported compounds and limitations, refer to [SUPPORTED_COMPOUNDS.md](docs/SUPPORTED_COMPOUNDS.md).

## Examples

| SMILES Input | Generated Name |
|---|---|
| `C` | methane |
| `CCCC` | butane |
| `CC=CC` | but-2-ene |
| `C=C=C` | propa-1,2-diene |
| `C#CC#CCCC` | hepta-1,3-diyne |
| `C=CCC#C` | pent-1-en-4-yne |
| `C#CC=CC=C` | hexa-1,3-dien-5-yne |

## Getting Started

### Prerequisites

- A C++ compiler supporting C++17 or later
- A terminal or command-line environment
- Git, if cloning the repository

### Installation

Clone the repository:

```bash
git clone https://github.com/ProblemSolverSA/IUPAC-Nomenclature-Software.git
cd IUPAC-Nomenclature-Software
```

### Compilation

```bash
g++ -std=c++17 -O2 main.cpp -o main
```

### Execution

On macOS and Linux:

```bash
./main
```

On Windows, compile using a compatible C++ compiler:

```bash
g++ -std=c++17 -O2 main.cpp -o main.exe
```

Then execute:

```powershell
.\main.exe
```

Enter the SMILES representation of a supported compound and confirm your input when prompted.

## Current Limitations

This software is currently in its early development stage.

- Branched and cyclic hydrocarbons are not yet supported.
- Functional groups and heteroatoms are not yet supported.
- Aromatic compounds and stereochemical descriptors are not yet supported.
- Complete SMILES syntax and chemical validity checking have not yet been implemented.
- The generated names have not undergone comprehensive independent validation.

## Development Roadmap

- [x] Straight-chain saturated hydrocarbons
- [x] Straight-chain unsaturated hydrocarbons
- [x] Multiple-bond locant comparison
- [x] Mixed double and triple bonds
- [ ] Comprehensive input validation
- [ ] Automated testing framework
- [ ] Branched hydrocarbons
- [ ] Cyclic hydrocarbons
- [ ] Functional groups and priority rules
- [ ] Aromatic compounds
- [ ] Stereochemical nomenclature
- [ ] Graph-based molecular representation
- [ ] Graphical user interface

The roadmap is subject to change as development progresses.

## Project Philosophy

This project is an exploration of the intersection of chemistry, mathematics and computer science.

Its objective is not merely to generate chemical names, but also to investigate how systematic chemical nomenclature can be represented through algorithms, data structures and computational logic.

The software is being developed incrementally, with each stage extending its capabilities while maintaining a foundation for future development.

## References

- [IUPAC Blue Book — Nomenclature of Organic Chemistry](https://iupac.qmul.ac.uk/BlueBook/)
- [Daylight SMILES Theory Manual](https://www.daylight.com/dayhtml/doc/theory/theory.smiles.html)

## Feedback and Bug Reports

Suggestions, feedback and reports of incorrect nomenclature are welcome.

Please use the repository's [Issues](https://github.com/ProblemSolverSA/IUPAC-Nomenclature-Software/issues) section to report bugs or propose improvements.

## Author

**Shivam Awasthi**

GitHub: [ProblemSolverSA](https://github.com/ProblemSolverSA)

## Copyright

Refer to [COPYRIGHT.md](docs/COPYRIGHT.md) for copyright information.

---

*An independently developed software project exploring the computational implementation of chemical nomenclature.*
