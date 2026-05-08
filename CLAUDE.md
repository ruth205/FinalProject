# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

# Prosthetic Arm Project — Claude Code Context

## Stack
- Firmware: ESP32 / PlatformIO / C++
- ML: Python 3.11, snnTorch, scikit-learn, numpy
- Power logging: Python + INA219 over I2C

## Conventions
- C++: follow Arduino style, use FreeRTOS tasks
- Python: type hints, docstrings on all functions
- Commit style: conventional commits (feat:, fix:, docs:)

## Key files
- firmware/include/config.h — all pin definitions, change here first
- ml/src/snn/ — the neuromorphic pipeline, our novel contribution
- firmware/src/main.cpp — FreeRTOS task structure
