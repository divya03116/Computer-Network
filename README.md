# Computer-Network

A collection of Computer Networks lab programs written in C using Linux sockets. Most topics come as a pair of programs (sender/receiver or client/server) that talk to each other over TCP or UDP on localhost, so each concept can be run and tested end to end.

Maintained by **Divya** ([@divya03116](https://github.com/divya03116)).

## Programs

| Folder | Topic |
|---|---|
| `Tcp_Hello` | Basic TCP client/server "Hello" exchange |
| `Udp_Hello` | Basic UDP client/server "Hello" exchange |
| `Tcp_File` | File transfer over TCP |
| `udp_file` | File transfer over UDP |
| `wireshark` | Simple TCP and UDP senders/receivers for capturing and inspecting packets in Wireshark |
| `bitStuffing` | Bit stuffing for frame delimiting |
| `byteStuffing` | Byte (character) stuffing for frame delimiting |
| `crc` | CRC (Cyclic Redundancy Check) error detection |
| `hammingCode` | Hamming code error detection and correction |
| `SimpleStopWait` | Simple Stop-and-Wait protocol |
| `StopWaitARQ` | Stop-and-Wait ARQ with acknowledgements and retransmission |
| `SlidingWindow` | Sliding window flow control |
| `GoBackN` | Go-Back-N ARQ |
| `SelectiveRepeat` | Selective Repeat ARQ |
| `dsss` | Direct Sequence Spread Spectrum |
| `fhss` | Frequency Hopping Spread Spectrum |
| `Classes` | IP address class identification |
| `FLSM` | Fixed Length Subnet Masking |
| `VLSM` | Variable Length Subnet Masking |
| `Dijkstra` | Dijkstra's shortest path routing |
| `bellmanFord` | Bellman-Ford shortest path routing |
| `negativeWeightCycle` | Negative weight cycle detection with Bellman-Ford |

## How to run

Compile the two programs in a folder with gcc, then run them in two terminals. Start the side that listens (calls `bind`/`listen`) first, then the side that connects or sends:

```
gcc sender.c -o sender
gcc receiver.c -o receiver
./sender
./receiver
```

The programs use port 8080 (TCP) or 8081 (UDP) on 127.0.0.1.

## Credits

Based on code from [Devanshish1Ganatra/ComputerNetwork](https://github.com/Devanshish1Ganatra/ComputerNetwork).
