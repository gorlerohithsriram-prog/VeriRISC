# VeriRISC — Setup Guide

## 1. Project Overview

VeriRISC is a RISC-V processor verification project. This guide documents the development environment, required tools, and initial simulation workflow.

The project uses the Ibex RISC-V core and Verilator for RTL simulation.

## 2. Development Environment

| Component | Configuration |
|---|---|
| Operating System | Ubuntu Linux (VirtualBox) |
| Editor | Visual Studio Code |
| Version Control | Git |
| C++ Compiler | G++ 13.3.0 |
| Build System | CMake 3.28.3 |
| Debugger | GDB 15.1 |
| RISC-V Compiler | riscv64-unknown-elf-gcc 13.2.0 |
| RTL Simulator | Verilator 5.020 |
| RISC-V Core | Ibex |
| Build Orchestration | FuseSoC 2.4.7 |

## 3. Repository Structure

```text
VeriRISC/
├── .github/
├── docs/
│   ├── setup_guide.md
│   ├── core_selection.md
│   └── ibex_study_notes.md
├── iss/
│   ├── include/
│   ├── src/
│   └── tests/
├── rtl/
│   ├── soc/
│   └── ibex/             # External Ibex checkout; ignored by Git
├── verif/
├── scripts/
├── README.md
├── LICENSE
└── .gitignore
```

## 4. C++ Development Environment

The following tools were installed and verified:

```bash
g++ --version
cmake --version
gdb --version
```

### Compile and run a C++ program

Example:

```bash
g++ -std=c++17 -Wall -Wextra -g hello.cpp -o hello
./hello
```

Explanation:

- `-std=c++17`: Uses the C++17 standard.
- `-Wall -Wextra`: Enables additional compiler warnings.
- `-g`: Includes debugging information.
- `-o hello`: Names the executable `hello`.

### CMake demonstration

A small calculator project was created to understand CMake-based builds.

The project was configured and built using:

```bash
cmake -S . -B build
cmake --build build
./build/calculator
```

The calculator successfully produced the expected output.

## 5. RISC-V GNU Toolchain

The RISC-V cross-compiler was installed and verified.

Check the compiler:

```bash
riscv64-unknown-elf-gcc --version
```

Verified version: 13.2.0.

A cross-compiler generates executable code for a target architecture different from the host machine.

In this project:

- Host architecture: x86-64 Ubuntu.
- Target architecture: RISC-V.

## 6. Spike ISA Simulator

Spike is the RISC-V ISA simulator. It can execute RISC-V programs and serve as a reference for checking processor behaviour.

The simulator was built from the official source repository:

```bash
git clone --recursive https://github.com/riscv-software-src/riscv-isa-sim.git
cd riscv-isa-sim

mkdir build
cd build

../configure --prefix=$HOME/.local
make -j$(nproc)
make install
```

Add the installed executable directory to PATH:

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

Verify:

```bash
spike --help
```

Note: Spike is an external development tool. Its source and build directory are not part of the VeriRISC source code.

## 7. Ibex Setup

Ibex is an open-source RISC-V processor core developed by lowRISC.

The repository was cloned inside the RTL directory:

```bash
cd ~/VeriRISC/rtl

git clone https://github.com/lowRISC/ibex.git
cd ibex
```

### FuseSoC installation

Ubuntu's externally managed Python environment prevents direct installation of arbitrary Python packages using system pip.

A virtual environment was therefore used.

Install the required Python virtual environment package:

```bash
sudo apt install python3.12-venv
```

Create and activate the environment:

```bash
mkdir -p ~/.venvs

python3 -m venv ~/.venvs/veririsc-ibex

source ~/.venvs/veririsc-ibex/bin/activate
```

Install FuseSoC:

```bash
pip install fusesoc
```

Verify:

```bash
fusesoc --version
```

Verified version: 2.4.7.

### Verilator verification

Check the installed simulator:

```bash
verilator --version
```

Verified version: 5.020.

### Build the Ibex Simple System

From the Ibex repository root, use FuseSoC to configure and build the Verilator simulation target.

The build uses the Ibex Simple System core:

```text
lowrisc:ibex:ibex_simple_system
```

The generated simulator executable is located at:

```text
build/lowrisc_ibex_ibex_simple_system_0/sim-verilator/Vibex_simple_system
```

The generated build directory contains Verilator-generated C++ files, object files, and the simulator executable.

## 8. Compiling the Ibex Hello Test

The Ibex repository provides a Simple System hello test.

Navigate to its directory:

```bash
cd ~/VeriRISC/rtl/ibex
```

Build the software:

```bash
make -C examples/sw/simple_system/hello_test \
CC=riscv64-unknown-elf-gcc \
ARCH=rv32imc_zicsr
```

### Compiler configuration

The architecture option is:

```text
rv32imc_zicsr
```

It specifies:

- RV32: 32-bit RISC-V base architecture.
- I: Integer instruction set.
- M: Integer multiplication and division.
- C: Compressed instructions.
- Zicsr: Control and Status Register instructions.

The Zicsr extension was explicitly included because the initial compilation failed when the compiler encountered CSR instructions.

The build successfully generated:

```text
hello_test.elf
hello_test.bin
hello_test.vmem
```

### File descriptions

| File | Description |
|---|---|
| `.elf` | Executable and linkable format containing the compiled program |
| `.bin` | Raw binary representation |
| `.vmem` | Memory initialization file for the simulator |

## 9. Running the Ibex Simulation

From the Ibex repository root:

```bash
cd ~/VeriRISC/rtl/ibex
```

Run the simulator using the generated VMEM file:

```bash
./build/lowrisc_ibex_ibex_simple_system_0/sim-verilator/Vibex_simple_system \
--meminit=ram,./examples/sw/simple_system/hello_test/hello_test.vmem
```

### Simulation output

The simulation successfully executed and produced:

```text
Hello simple system
DEADBEEF
BAADF00D
Tick!
Tick!
Tick!
Tick!
Tick!
```

### Generated simulation files

The simulation generated:

| File | Purpose |
|---|---|
| `ibex_simple_system.log` | ASCII output from the simulated program |
| `ibex_simple_system_pcount.csv` | Performance counter information |
| `trace_core_00000000.log` | Instruction execution trace |

Inspect the program output:

```bash
cat ibex_simple_system.log
```

Inspect the generated files:

```bash
ls -lh ibex_simple_system*
ls -lh trace_core_00000000.log
```

## 10. Simulation Statistics

The successful simulation reported:

| Metric | Observed Value |
|---|---:|
| Executed cycles | 13,274 |
| Performance counter cycles | 478 |
| Instructions retired | 261 |

These values were observed in the completed simulation run.

The simulator's executed-cycle statistic and the performance-counter cycle value are different measurements and should not be treated as interchangeable.

## 11. Important Build Issues and Solutions

### Issue 1: Python externally managed environment

**Problem:**

```text
error: externally-managed-environment
```

**Cause:**

Ubuntu protects its system-managed Python installation from arbitrary pip modifications.

**Solution:**

Created a Python virtual environment and installed FuseSoC inside it.

### Issue 2: Missing RISC-V compiler

**Problem:**

```text
riscv32-unknown-elf-gcc: No such file or directory
```

**Cause:**

The Ibex example Makefile expected a compiler executable with the `riscv32` prefix, while the installed compiler used the `riscv64` prefix.

**Solution:**

Explicitly supplied the installed compiler:

```bash
CC=riscv64-unknown-elf-gcc
```

### Issue 3: Missing Zicsr extension

**Problem:**

```text
unrecognized opcode
extension `zicsr' required
```

**Cause:**

The initial architecture configuration did not explicitly include the Zicsr extension.

**Solution:**

Used:

```bash
ARCH=rv32imc_zicsr
```

The software then compiled successfully.

### Issue 4: ELF loader warning

An initial ELF-based simulation reported:

```text
Program header ... is not of type PT_LOAD; ignoring.
```

The simulator continued running. The VMEM-based run also completed and produced the expected ASCII output.

## 12. Git and External Dependencies

Ibex is maintained as a separate upstream Git repository.

It is ignored by the main VeriRISC repository using:

```gitignore
rtl/ibex/
```

This prevents the complete external source tree and generated build files from being added accidentally to the main repository.

The Ibex source can be obtained separately using the cloning instructions in this guide.

## 13. Current Status

- [x] Ubuntu development environment configured.
- [x] GitHub repository created.
- [x] C++ compiler, CMake and GDB verified.
- [x] C++ compilation and debugging exercises completed.
- [x] RISC-V GCC installed.
- [x] Spike built and installation attempted; final execution verification to be recorded separately.
- [x] Ibex cloned.
- [x] FuseSoC installed.
- [x] Ibex Simple System built using Verilator.
- [x] Ibex hello test compiled.
- [x] VMEM-based RTL simulation executed.
- [x] Simulation output verified.
- [x] Performance statistics and instruction trace generated.

---

**Project:** VeriRISC  
**Document:** Setup Guide  
**Version:** 1.0
