# Distributed Train Supervision Engine

An enterprise-grade, high-performance C++ simulation and supervision engine for autonomous train networks. This project demonstrates strict Object-Oriented Programming (OOP) principles, multi-threading, asynchronous logging, and real-time Socket communication.

## Architecture

The system is cleanly decoupled into a C++ Backend Engine and a Python/Web Frontend Tooling layer.

```mermaid
graph TD
    subgraph C++ Core Engine
        NM[NetworkManager] --> |Manages| T[Trains]
        T --> |Kinematics & ATP| T
        NM --> |JSON Telemetry| TCP[TcpServer Socket]
        NM --> |Logs| L[Async Logger]
        TP[ThreadPool] --> |Executes| NM
        TP --> |Executes| TCP
    end

    subgraph Web Tooling
        TCP --> |Raw TCP Stream| PB[Python asyncio Bridge]
        PB --> |WebSockets| UI[HTML5/JS Dashboard]
    end
```

### Core Features
1. **Automatic Train Protection (ATP)**: The `NetworkManager` acts as a real-time supervisor. If a train encroaches on the safe braking distance of a leading train, the ATP system forcefully overrides the train's throttle and applies emergency kinematic braking.
2. **Custom O(1) Memory Pool (Free List)**: Overrides class-specific `operator new` and `operator delete` to allocate trains from a pre-allocated static memory pool. This completely bypasses the OS-level `malloc`/`new`, eliminating dynamic allocation latency and memory fragmentation during the real-time simulation loop.
3. **Thread-Safe Asynchronous Logger**: Implements the Singleton pattern with a lock-free consumer queue. The main physics simulation thread enqueues log strings instantly, while a background thread flushes them to disk (preventing disk I/O from blocking real-time physics).
4. **Custom ThreadPool**: Avoids the overhead of spawning standard threads continuously. Worker threads handle TCP broadcast packets and background tasks simultaneously.
5. **Python WebSocket Bridge**: A modern Python 3 `asyncio` bridge that acts as a middleware router, transforming raw C++ POSIX socket streams into WebSocket packets for browser consumption.

## Build and Run Instructions

### 1. Build the C++ Engine
```bash
cd train_core
make
./train_supervision_engine
```

### 2. Run the Web Tooling
In a separate terminal window:
```bash
cd web_tooling
pip install websockets
python3 bridge.py
```

### 3. Open the Dashboard
Open `web_tooling/index.html` in any web browser. You will see real-time train positions and ATP collision-avoidance braking interventions automatically kicking in when trains get too close!
