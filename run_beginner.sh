#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
g++ -std=c++17 HostelBeginner.cpp -o HostelBeginner -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./HostelBeginner
