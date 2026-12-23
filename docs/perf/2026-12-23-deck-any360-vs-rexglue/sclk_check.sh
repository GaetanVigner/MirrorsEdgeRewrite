#!/bin/bash
cd ~/any360-tests/results
for d in me-jumps-ab me-settings me-rexglue-ab; do
  f=$(ls $d/*.usage.txt | head -1)
  echo "$d $(stat -c %y "$f" | cut -c1-16) sclk $(awk 'NR>1 && $1>=60 && $1<=120 {n++; s+=$3} END{print s/n}' "$f")"
done
journalctl -k -b --no-pager 2>/dev/null | grep -iE 'amdgpu.*(smu|dpm|clock|throttl|reset|fault)' | tail -5
journalctl -b --no-pager --since '-4h' 2>/dev/null | grep -iE 'steamos-manager|gpu_clock|perf_level|tdp' | tail -5
