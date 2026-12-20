# RISC-V Core Selection for VeriRISC

## 1. Objective

The objective of VeriRISC is to develop a RISC-V processor verification environment.

The project aims to verify processor behaviour by comparing RTL execution against independent reference models.

The selected processor core should provide:

- A synthesizable RISC-V RTL implementation.
- Support for simulation using Verilator.
- A usable software execution environment.
- Sufficient documentation.
- A practical platform for developing verification infrastructure.

Two open-source RISC-V processor cores were considered:

1. PicoRV32
2. Ibex

## 2. PicoRV32

PicoRV32 is a small, configurable RISC-V processor core.

### Advantages

- Relatively simple RTL implementation.
- Lightweight design.
- Easier initial integration.
- Suitable for understanding basic processor datapaths.
- Useful for learning RISC-V processor implementation.

### Limitations for this project

- Its simpler design provides less exposure to some advanced processor implementation and verification concepts.
- A separate verification environment would need to be developed for the project's requirements.

## 3. Ibex

Ibex is an open-source, 32-bit RISC-V processor core developed by lowRISC.

### Advantages

- Supports the RV32 RISC-V architecture.
- Has a documented RTL implementation.
- Provides a Simple System simulation environment.
- Supports Verilator-based simulation.
- Includes an existing software and simulation workflow.
- Provides useful instruction trace and performance-counter information.
- Offers a practical platform for learning processor verification.

### Initial Integration Experience

Ibex was cloned into the VeriRISC RTL directory.

The Simple System was successfully built using FuseSoC and Verilator.

The supplied `hello_test` software was compiled using the RISC-V GNU toolchain and executed in the Verilator simulation.

The simulation produced the expected ASCII output:

```text
Hello simple system
DEADBEEF
BAADF00D
Tick!
```

This demonstrated that the Ibex simulation environment was operational.

## 4. Comparison

| Feature | PicoRV32 | Ibex |
|---|---|---|
| Architecture | RISC-V | RISC-V |
| Design complexity | Relatively simple | More feature-rich |
| Initial integration | Simpler | More involved |
| Verilator support | Yes | Yes |
| Existing simulation environment | Available | Simple System |
| Documentation | Available | Extensive |
| Learning focus | Basic CPU implementation | CPU architecture and verification |
| VeriRISC selection | Not selected | Selected |

## 5. Final Decision

**Selected Core: Ibex**

Ibex was selected as the primary RTL processor for VeriRISC.

The decision was based on:

1. Availability of a documented RTL implementation.
2. Support for Verilator simulation.
3. Availability of the Simple System environment.
4. Availability of instruction traces and performance counters.
5. Suitability for developing a structured processor verification environment.

PicoRV32 remains a useful alternative for future experiments and comparisons.

## 6. Planned Verification Architecture

The planned VeriRISC verification environment consists of:

```text
                  Test Programs
                       |
             +---------+---------+
             |                   |
             v                   v
        Ibex RTL Core       Reference Model
             |                   |
             v                   v
         Verilator           C++ ISS
             |                   |
             +---------+---------+
                       |
                       v
                Result Comparison
                       |
                       v
                Verification Report
```

Spike may also be used as an independent reference simulator for architectural behaviour.

The verification environment will eventually compare instruction execution and architectural state between the Ibex RTL and the reference models.

## 7. Future Work

- Study the Ibex RTL architecture.
- Understand the instruction execution pipeline.
- Identify architectural state such as the program counter and registers.
- Develop an independent C++ golden model.
- Implement instruction-level comparison.
- Develop automated test generation.
- Add functional coverage and regression testing.
- Investigate mismatches and maintain a bug log.

---

**Project:** VeriRISC  
**Selected Processor:** Ibex  
**Document:** Core Selection  
**Version:** 1.0
