#!/bin/sh
set -eu

echo "[UPF-LAB] Interfaces:"
ip -br link

# Docker assigns the addresses. Bring both interfaces up and enable forwarding.
ip link set eth0 up
ip link set eth1 up
sysctl -w net.ipv4.ip_forward=1
sysctl -w net.ipv4.conf.all.rp_filter=0

# Routes are directly connected; the remote-side routes are installed in
# the source and sink containers.
echo "[UPF-LAB] Routing table:"
ip route

# A clsact qdisc gives us ingress and egress hook points for future filter work.
tc qdisc replace dev eth0 clsact
tc qdisc replace dev eth1 clsact

echo "[UPF-LAB] Ready. Try: tc-lab show eth1"
echo "[UPF-LAB] Or: tc qdisc show dev eth0"
