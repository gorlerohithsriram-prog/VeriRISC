# VeriRISC

### RISC-V Processor Verification Framework

VeriRISC is a processor verification project focused on validating RISC-V processor implementations using a C++ golden reference model, RTL simulation, and automated testing.

The project aims to develop a verification environment that compares expected processor behaviour against actual RTL execution and identifies functional mismatches.

## Project Objectives

- Develop a C++ golden reference model for RV32I.
- Integrate an existing RISC-V RTL processor.
- Perform lockstep verification using Verilator.
- Generate randomized instruction sequences.
- Develop functional coverage and assertion-based checks.
- Automate regression testing and failure reporting.
- Explore AXI-Lite verification using SystemVerilog UVM.

## Verification Architecture

```text
       Assembly / C Programs
                |
                v
       Instruction Generator
                |
          +-----+-----+
          |           |
          v           v
     C++ Golden    RISC-V RTL
       Model        Processor
          |           |
          v           v
      Expected      Actual
       Results      Results
          |           |
          +-----+-----+
                |
                v
        Lockstep Comparator
                |
          +-----+-----+
          |           |
          v           v
         PASS        FAIL
          |           |
          v           v
       Coverage    Bug Analysis
```

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Golden reference model |
| SystemVerilog | RTL and verification |
| Verilator | RTL simulation |
| Python | Random test generation and automation |
| CMake | C++ build system |
| GTKWave | Waveform analysis |
| Git & GitHub | Version control and collaboration |

## Repository Structure

- `iss/` - C++ instruction set simulator and reference model.
- `rtl/` - RISC-V processor integration and SoC peripherals.
- `verif/` - Verification environment, generators, assertions and coverage.
- `scripts/` - Simulation and regression automation.
- `docs/` - Architecture, verification plans, coverage and bug reports.
- `.github/` - Continuous integration workflows.

## Build and Run

Build and simulation instructions will be added as the implementation progresses.

The intended workflow is:

1. Build the C++ reference model.
2. Compile the RTL simulation using Verilator.
3. Execute directed and randomized tests.
4. Compare processor execution results.
5. Generate verification reports.

## Verification Results

| Metric | Status |
|---|---|
| C++ reference model | In development |
| RTL integration | In development |
| Lockstep verification | Planned |
| Random instruction testing | Planned |
| Functional coverage | Planned |
| Regression automation | Planned |
| UVM AXI-Lite verification | Planned |

Results will be updated as verification components become functional.

## Documentation

Detailed project documentation is maintained in the `docs/` directory.

## Project Status

🚧 Under active development.

## License

See the [LICENSE](LICENSE) file.
