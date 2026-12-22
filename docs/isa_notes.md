# RISC-V ISA Notes

## 1. Introduction

RISC-V is an open-standard Instruction Set Architecture (ISA).

The Ibex processor used in VeriRISC implements the RV32 architecture. Its base integer instruction set is RV32I, with additional extensions enabled in the selected configuration.

A standard RISC-V instruction is 32 bits long. The compressed extension (RVC) also supports 16-bit instructions.

## 2. RISC-V Instruction Formats

RV32I has six main instruction formats:

- R-type
- I-type
- S-type
- B-type
- U-type
- J-type

### 2.1 R-type

Used for register-to-register arithmetic and logical operations.

| funct7 | rs2 | rs1 | funct3 | rd | opcode |
|---|---|---|---|---|---|
| 7 bits | 5 bits | 5 bits | 3 bits | 5 bits | 7 bits |

Example:

`add a5, a2, s1`

- rd = x15
- rs1 = x12
- rs2 = x9
- Operation: a5 = a2 + s1

### 2.2 I-type

Used for immediate arithmetic, loads and other operations.

| Immediate | rs1 | funct3 | rd | opcode |
|---|---|---|---|---|
| 12 bits | 5 bits | 3 bits | 5 bits | 7 bits |

Example:

`addi a0, a0, -273`

Operation: a0 = a0 - 273.

### 2.3 S-type

Used for store instructions.

| imm[11:5] | rs2 | rs1 | funct3 | imm[4:0] | opcode |
|---|---|---|---|---|---|
| 7 bits | 5 bits | 5 bits | 3 bits | 5 bits | 7 bits |

Example:

`sw zero, 0(s10)`

Stores the value of x0 at memory address s10 + 0.

### 2.4 B-type

Used for conditional branching.

| imm[12\|10:5] | rs2 | rs1 | funct3 | imm[4:1\|11] | opcode |
|---|---|---|---|---|---|
| 7 bits | 5 bits | 5 bits | 3 bits | 5 bits | 7 bits |

Example:

`bge s10, s11, 1003b6`

Branches if signed s10 >= s11.

### 2.5 U-type

Used for instructions that operate on upper immediate values.

| Immediate[31:12] | rd | opcode |
|---|---|---|
| 20 bits | 5 bits | 7 bits |

Example:

`lui a0, 0xdeadc`

Loads the upper immediate into a0:

`a0 = 0xDEADC000`

### 2.6 J-type

Used for unconditional jumps.

| Immediate[20\|10:1\|11\|19:12] | rd | opcode |
|---|---|---|
| 20 bits | 5 bits | 7 bits |

Example:

`jal ra, 0x16`

Stores the return address in ra and jumps to the target address.

## 3. Instructions Decoded from Ibex

The following instructions were obtained using:

`riscv64-unknown-elf-objdump -d hello_test.elf`

| Address | Machine Code | Assembly | Format |
|---|---|---|---|
| 0x100000 | 3480006f | j 100348 | J |
| 0x1003a8 | 01bd5763 | bge s10,s11,1003b6 | B |
| 0x1003ac | 000d2023 | sw zero,0(s10) | S |
| 0x100292 | 00853433 | sltu s0,a0,s0 | R |
| 0x1003f2 | 0c650513 | addi a0,a0,198 | I |
| 0x1003f8 | deadc537 | lui a0,0xdeadc | U |
| 0x1003fc | eef50513 | addi a0,a0,-273 | I |
| 0x100318 | 009607b3 | add a5,a2,s1 | R |
| 0x10024e | fee59de3 | bne a1,a4,100248 | B |
| 0x1003ba | 016000ef | jal ra,1003d0 | J |

## 4. GTKWave Observation

A waveform was generated using Verilator and opened using GTKWave.

<img width="928" height="566" alt="photo" src="https://github.com/user-attachments/assets/84ca02db-e6be-4ec5-a924-24a1ecae3fb4" />

The following RVFI signals were observed:

| Signal | Description |
|---|---|
| rvfi_pc_rdata | PC of the retiring instruction |
| rvfi_pc_wdata | Next PC |
| rvfi_insn | Retired instruction encoding |
| rvfi_valid | Indicates valid retirement information |
| rvfi_rd_addr | Destination register address |
| rvfi_rd_wdata | Destination register write data |
| rvfi_rs1_addr | First source register address |
| rvfi_rs1_rdata | First source register data |
| rvfi_rs2_addr | Second source register address |
| rvfi_rs2_rdata | Second source register data |

### Example Observation

Instruction:

`0x10500073`

Decoded as:

`wfi`

WFI means Wait For Interrupt.

Observed PC values:

- PC before: 0x00100468
- PC after: 0x0010046C

The PC advances by 4 bytes for this 32-bit instruction.

## 5. Important Concepts Learned

1. RISC-V instructions are encoded into machine code.
2. The opcode identifies the general instruction operation.
3. Register fields identify source and destination registers.
4. Immediate values are encoded differently in different instruction formats.
5. Branch and jump instructions use signed, aligned offsets.
6. RVFI exposes instruction execution information for verification.
7. GTKWave helps visualize processor signals over simulation time.

## 6. Tools Used

- Ibex RISC-V processor
- Verilator
- GTKWave
- RISC-V GCC toolchain
- RISC-V objdump
- FuseSoC

## 7. Next Steps

- Understand the Ibex pipeline.
- Study instruction fetch and decode.
- Develop a C++ golden reference model.
- Compare RTL execution against the reference model.
- Build automated instruction-level verification.
