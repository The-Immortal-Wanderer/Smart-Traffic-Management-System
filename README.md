# 🚦 Smart Traffic Management System

An intelligent C++ application designed to simulate and optimize city traffic through dynamic vehicle routing, adaptive signal management, and real-time congestion monitoring.

## 📋 Table of Contents
- [Introduction](#introduction)
- [Features](#features)
- [Requirements](#requirements)
- [Installation & Usage](#installation--usage)
- [System Architecture](#system-architecture)
- [Algorithms](#algorithms)
- [Main Menu Options](#main-menu-options)
- [Classes and Methods](#classes-and-methods)
- [Demo](#demo)

## 🌟 Introduction

The Smart Traffic Management System is a C++ application designed to simulate and manage city traffic networks. It leverages graph theory and advanced pathfinding algorithms to optimize traffic flow, reduce congestion, and prioritize emergency vehicles. The system dynamically adjusts traffic signals based on congestion metrics and automatically reroutes vehicles when road blockages occur.

## 🔥 Features

- **Dynamic Traffic Network**: Supports up to 26 intersections (A-Z) with weighted edges representing travel time; initializes from CSV data for flexible network configuration
- **Dual Pathfinding Algorithms**: Implements both Dijkstra's and A* algorithms with multi-factor cost evaluation (travel time + congestion penalty + signal timing overhead)
- **Adaptive Traffic Signal Management**: Automatically adjusts green light duration (2-second increments per vehicle) based on real-time congestion, reducing wait times
- **Priority-based Emergency Routing**: Emergency vehicles receive automatic high-priority queue positioning and bypass congestion penalties for faster routing
- **Real-time Congestion Tracking**: Monitors vehicle density per road segment; displays color-coded status (🟢 low / 🟡 medium / 🔴 high congestion)
- **Dynamic Road Closure Handling**: Blocks/unblocks roads and automatically recalculates optimal paths for affected vehicles
- **Live Traffic Simulation**: Simulates vehicle movement step-by-step with per-vehicle path updates, congestion adjustments, and detailed state logging

## Requirements

- **C++ Compiler**: C++11 or higher (g++, clang, or MSVC)
- **CSV Data Files**: Must be in the same directory as the executable:
  - `road_network.csv` - Network topology (vertex_from, vertex_to, travel_time)
  - `road_closures.csv` - Initial blocked roads (vertex_from, vertex_to, status)
  - `traffic_signals.csv` - Signal timings (intersection, green_time)
  - `vehicles.csv` - Normal vehicles (vehicle_id, start, end)
  - `emergency_vehicles.csv` - Emergency vehicles (vehicle_id, start, end, priority)

## Installation & Usage

**Compile the project:**
```bash
g++ -o traffic_system project.cpp
```

**Run the application:**
```bash
./traffic_system
```

The system will automatically load all CSV files and display the interactive menu.

## System Architecture

### Data Structure Overview
The system uses an **adjacency list representation** with linked lists for O(E) edge traversal efficiency:
- **Vertex Array**: 26 slots (A-Z intersections) with adjacency linked list for outgoing edges
- **Edge Nodes**: Store destination vertex, travel time, blocking status, and congestion count
- **Vehicle Linked List**: Maintains normal and emergency vehicles with priority-based ordering (emergency vehicles at head)

## Algorithms

### Dijkstra's Shortest Path Algorithm
- **Time Complexity**: O(V²) with array-based implementation
- **Cost Function**: `weight = travel_time + (congestion × 4) + (200 / green_time)`
- **Use Case**: Balanced routing for normal vehicles with congestion awareness
- **Advantage**: Guaranteed optimal path given consistent weights

### A* Pathfinding Algorithm
- **Time Complexity**: O(E log V) with priority queue
- **Heuristic**: Distance-based (customizable for Euclidean or Manhattan distance)
- **Cost Function**: `f(n) = g(n) + h(n)` where g(n) is actual cost and h(n) is heuristic estimate
- **Use Case**: Emergency vehicle routing with faster computation
- **Advantage**: Faster than Dijkstra when heuristic is admissible

### Multi-Factor Cost Evaluation
Both algorithms evaluate edges using a composite weight that penalizes:
- High congestion (4 units per vehicle on edge)
- Poor signal timing (200 / green_time, inversely proportional)
- Baseline travel time


## Main Menu Options

**Interactive CLI with 11 operational modes:**

1. **Display City Traffic Network** - Visualizes network topology with edges and travel times
2. **Add or Update Edge** - Dynamically adds/modifies road connections and travel times
3. **Traffic Signal Status** - Shows current green light timings with color-coded urgency (🟢/🟡/�)
4. **Display Congestion Status** - Real-time vehicle count per road with severity indicators
5. **Display Blocked Roads** - Lists currently unavailable routes
6. **Route All Vehicles** - Batch routes all vehicles using selected algorithm (Dijkstra/A*)
7. **Route Emergency Vehicle** - On-demand emergency routing with highest priority
8. **Mark Road Blocked** - Toggle road availability and trigger automatic path recalculation
9. **Simulate All Paths** - DFS-based path enumeration between two intersections
10. **Simulate Movement of Cars** - Step-by-step traffic flow simulation with per-vehicle tracking
11. **Quit** - Exit application

## Classes and Methods
### `Vehicle`
- **Attributes:** `v_Id`, `route_start`, `route_end`, `priority`, `path`, `next`
- **Methods:** `getVId()`, `getRouteStart()`, `getRouteEnd()`, `getPriority()`, `getPath()`, `getNext()`, `setVId()`, `setRouteStart()`, `setRouteEnd()`, `setPriority()`, `setNext()`, `setpath()`

### `Edge`
- **Attributes:** `vertex_Id`, `travel_time`, `is_blocked`, `next`, `congestion`
- **Methods:** `getVertexId()`, `getTravelTime()`, `getIsBlocked()`, `getNext()`, `getCongestion()`, `setVertexId()`, `setTravelTime()`, `setIsBlocked()`, `setNext()`, `setCongestion()`

### `Vertex`
- **Attributes:** `vertex_Id`, `connected_Vertex`, `green_time`
- **Methods:** `getVertexId()`, `getConnectedVertex()`, `getGreenTime()`, `setVertexId()`, `setConnectedVertex()`, `setGreenTime()`, `addEdge()`, `markEdgeBlocked()`

### `Traffic_System`
- **Attributes:** `adjacency_list`, `vehicle_List`
- **Methods:** `recursiveDFS()`, `getVehicleList()`, `initAdjacencyList()`, `setRoadClosures()`, `setSignalTime()`, `setVehiclesList()`, `setEmergencyVehicle()`, `displayTrafficNetwrok()`, `displayVehicles()`, `displaySignalTime()`, `displayBlockedRaod()`, `dijkstra()`, `aStar()`, `setVehiclesPath()`, `setConjestions()`, `changeGreenTime()`, `addEdge()`, `displayConjestion()`, `markRoadBlocked()`, `stimulateMovement()`, `displayAllPaths()`

## Demo

### Main Menu
![image](https://github.com/user-attachments/assets/df28e8df-cff8-4c67-b831-b2f8c43771fb)

### The City Traffic Network
![WhatsApp Image 2024-12-08 at 19 56 07_63327645](https://github.com/user-attachments/assets/1803e10c-c468-4a58-8e27-f0163ac14937)

### Add/Update Edge
![WhatsApp Image 2024-12-08 at 19 57 02_32d92314](https://github.com/user-attachments/assets/3f376a84-73d7-4c7e-b90f-bfa9a55db09b)

### Current Intersection Green Times
![WhatsApp Image 2024-12-08 at 20 40 16_36ca2cb7](https://github.com/user-attachments/assets/c3286da2-4fa5-4b1a-9021-5247c2fc5f93)

### Current Congestion Levels
![WhatsApp Image 2024-12-08 at 20 53 40_69f6c156](https://github.com/user-attachments/assets/431c4275-1661-4ca4-aa9c-f22b582ed16a)

### Current Blocked Roads
![WhatsApp Image 2024-12-08 at 21 03 46_4fd63b83](https://github.com/user-attachments/assets/a846181b-d1f1-4e65-8412-4c42626922d4)

### Simulating Vehicle Routing
![WhatsApp Image 2024-12-08 at 21 50 41_8524f45b](https://github.com/user-attachments/assets/23470487-f777-474c-831a-cfc75e1f4478)

### Simulating Emergency Vehicle Routing
![WhatsApp Image 2024-12-08 at 22 03 48_42a68f1f](https://github.com/user-attachments/assets/9cdf30ff-32d2-4eeb-803b-8aee3628fc69)

![WhatsApp Image 2024-12-08 at 22 03 48_29054960](https://github.com/user-attachments/assets/7ef9e04b-9bcb-461f-90ab-9ec9e380a7c2)

### Updating Road Blocked Status
![WhatsApp Image 2024-12-08 at 22 28 10_3cac60f6](https://github.com/user-attachments/assets/b36553a2-0c14-47b4-8c3a-a6c71fdd5261)

![WhatsApp Image 2024-12-08 at 22 28 11_a2c031a5](https://github.com/user-attachments/assets/8cd62847-a079-4b83-b1aa-819a98dfb427)

### Simulating All Paths
![WhatsApp Image 2024-12-08 at 22 33 40_01a7b1f8](https://github.com/user-attachments/assets/6abe92c6-c9c1-4f13-b701-2661bc3485e1)

### Simulating Movement In Traffic
![WhatsApp Image 2024-12-08 at 23 17 55_c195b2be](https://github.com/user-attachments/assets/ee47e64f-0748-4f44-9612-e366d9ad849b)

![WhatsApp Image 2024-12-08 at 23 19 49_b2e9c56a](https://github.com/user-attachments/assets/0e8fb8c4-0c67-4523-ac6a-dc6d351dc8e9)