#!/usr/bin/env bash

echo "=================================="
echo "       VeriRISC Setup Check"
echo "=================================="

check_tool() {
    if command -v "$1" >/dev/null 2>&1; then
        echo "[OK] $1 is installed"
    else
        echo "[MISSING] $1 is not installed"
    fi
}

echo ""
echo "Checking development tools..."

check_tool gcc
check_tool g++
check_tool cmake
check_tool gdb

echo ""
echo "Checking RISC-V tools..."

check_tool riscv64-unknown-elf-gcc
check_tool riscv64-unknown-elf-objdump
check_tool spike

echo ""
echo "Checking HDL tools..."

check_tool verilator
check_tool gtkwave

echo ""
echo "Checking FuseSoC..."

if command -v fusesoc >/dev/null 2>&1; then
    fusesoc --version
else
    echo "[MISSING] FuseSoC (activate the Ibex virtual environment)"
fi

echo ""
echo "=================================="
echo "       Setup check completed"
echo "=================================="
