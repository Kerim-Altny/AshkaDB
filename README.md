# 🔥 AshkaDB (High-Performance In-Memory Key-Value Store)

AshkaDB is a lightweight, multi-threaded, in-memory key-value store built from scratch in **C++**. Designed as a high-performance alternative for learning advanced system programming concepts, it features a custom TCP protocol, binary persistence, and a secure authentication layer.

It comes equipped with a modern **Real-Time Dashboard** built with **Python (Streamlit)** for visual management and monitoring.

## 🚀 Why This Project?
This project was built to master the core concepts of database engineering:
* **Memory Management:** Manual pointer manipulation without smart pointers.
* **Data Structures:** Custom Hash Map implementation using Chaining (Linked Lists).
* **Algorithms:** Usage of **FNV-1a** hashing algorithm for efficient distribution.
* **Networking:** Low-level TCP socket programming using **Winsock API**.
* **System Design:** Client-Server architecture with a stateless Admin Dashboard.

## 🛠️ Tech Stack & Features

### 🧠 Core Engine (C++)
* **Custom Hash Map:** Implements dynamic resizing (Rehashing) and collision handling via linked lists.
* **Binary Persistence:** Saves and loads data snapshots to disk (`data.db`) using optimized binary serialization.
* **Thread Safety:** Uses `std::mutex` to ensure safe concurrent access.

### 🌐 Server & Networking
* **Protocol:** Custom text-based protocol similar to Redis (e.g., `SET key value`).
* **Security:** Simple Authentication layer (`AUTH` command) prevents unauthorized access.
* **Concurrency:** Handles multiple clients via standard blocking I/O (can be extended to non-blocking).

### 📊 Admin Dashboard (Python)
* Built with **Streamlit** for rapid UI development.
* Features:
    * Real-time data visualization.
    * CRUD operations (Create, Read, Update, Delete).
    * Server health status monitoring via TCP Pings.

## 📦 Installation & Usage

### 1. Build the Server (C++)
Requires a C++ compiler (MinGW/g++ recommended for Windows).

```bash
cd src
g++ server.cpp hash_map.cpp -o AshkaServer -lws2_32
./AshkaServer
```
The server will start listening on PORT 9999 with default password 1234.
### 2. Run the Dashboard (Python)
Requires Python 3.x and libraries.
```bash
pip install streamlit pandas
cd src
streamlit run dashboard.py
```
The dashboard will open in your browser automatically.
## 👨‍💻 Command Line Interface (CLI)

You can connect using the provided `client.cpp` or via Telnet/Netcat.

| Command | Description |
| :--- | :--- |
| `AUTH <pass>` | Authenticate session |
| `SET <k> <v>` | Store key-value | 
| `GET <k>` | Retrieve value | 
| `DEL <k>` | Delete key | 
| `SAVE` | Persist to disk | 
| `DUMP` | Get all data | 
## 📜 License
This project is open-source and created for educational purposes to demonstrate system programming skills.
