# Smart Ambulance Routing System (Haldwani City Network)
> **Graphic Era Hill University (GEHU), Dehradun/Haldwani Campus, Uttarakhand, India**
> *B.Tech Computer Science & Engineering (B.Tech CSE) — Design & Analysis of Algorithms (DAA) Project*

---

## 📋 Project Overview
This project models the real road network of **Haldwani, Uttarakhand** as a weighted undirected graph of **6 Nodes and 9 Edges**. The system computes all-pairs shortest paths using the **Floyd-Warshall Algorithm** to route ambulances dynamically from intermediate city junctions to the nearest hospitals, taking active traffic congestion and custom road lengths into account.

It is implemented in two parallel versions matching academic requirements:
1. **Interactive Web Dashboard (`index.html`)**: A self-contained HTML5/CSS3/JS frontend featuring animated SVG maps, a live dynamic programming visual tracer, a simulated C execution console, and double ambulance tracking.
2. **Standard C Program (`main.c`)**: A command-line program matching university lab submission standard.

---

## 🗺️ Haldwani Graph Structure
```
          [Node 1: Kathgodam]
             /           \
            / (4km)       \ (6km)
           /               \
[Node 0: Station] --(7km)-- [Node 2: Tikonia] --(4km)-- [Node 3: Mukhani]
                             \                           /          \
                              \ (5km)                   / (3km)      \ (6km)
                               \                       /              \
                           [Node 4: Sushila Tiwari (H)] -----(4km)----- [Node 5: Base (H)]
```

### Nodes Configuration:
- **Node 0**: Ambulance Station *(Start node)*
- **Node 1**: Kathgodam *(Intersection)*
- **Node 2**: Tikonia Chauraha *(Intersection)*
- **Node 3**: Mukhani *(Intersection)*
- **Node 4**: Sushila Tiwari Hospital *(Target Hospital)*
- **Node 5**: Base Hospital *(Target Hospital)*

### Base Distances (Edges):
- `0–1`: 4 km | `0–2`: 7 km | `1–2`: 3 km
- `1–3`: 6 km | `2–3`: 4 km | `2–4`: 5 km
- `3–4`: 3 km | `3–5`: 6 km | `4–5`: 4 km

---

## 🛠️ The 5-Layer Project Architecture

This application was structured and built from bottom up according to the following layers:

1. **Layer 1 — Data & Graph**: Definition of nodes, edges, base lengths, and traffic congestion multipliers (Low `1.0x`, Medium `1.5x`, High `2.5x`).
2. **Layer 2 — C Language & JS Algorithms**: Parallel core implementations of the weight matrix generator (`buildWeightMatrix`), the $O(V^3)$ state relaxation triple loop (`floydWarshall`), and path reconstruction (`getPath`).
3. **Layer 3 — UI Sections (Tabbed Layout)**: Styling a responsive cyberpunk dashboard using CSS grids and variables, displaying five dedicated tabs:
   - **Map & Simulation**: Interactive SVG visual map.
   - **Algorithm Trace**: Dynamic step-by-step FW tracer.
   - **C Source Code**: Syntax-highlighted C program reference.
   - **Distance Matrix**: Final Shortest Paths state table.
   - **Results & Comparison**: Side-by-side performance cards.
4. **Layer 4 — Advanced Features**:
   - **Step-by-Step animation tracer** with variable speed control.
   - **Double Ambulance Dispatch** showing routes in distinct colors.
   - **Clickable Edge Editor** allowing manual distance custom input in km.
   - **Printf Console Mockup** printing terminal execution logs.
5. **Layer 5 — File Structure & Deployment**: A single self-contained document ready to be pushed to **GitHub Pages** for instant deployment.

---

## 🚀 How to Run the Project

### 1. Web Simulation Dashboard
Simply open **`index.html`** in any web browser.
- No web servers are required.
- Zero dependencies: runs client-side.

### 2. C Programming Version
Compile and run **`main.c`** in any C compiler (GCC, Code::Blocks, Dev-C++, Turbo C):

Using GCC Terminal command:
```bash
# Compile
gcc main.c -o main.exe

# Execute
.\main.exe
```

---

## 📝 GitHub Pages Deployment Guide
To publish this project as a live portfolio link:
1. Create a new repository on [GitHub](https://github.com/) named `smart-ambulance-routing`.
2. Initialize and push your files:
   ```bash
   git init
   git add .
   git commit -m "Initial commit - Smart Ambulance Routing"
   git branch -M main
   git remote add origin https://github.com/YOUR_USERNAME/smart-ambulance-routing.git
   git push -u origin main
   ```
3. On GitHub, go to **Settings** -> **Pages**.
4. Under **Build and deployment**, set **Source** to **Deploy from a branch**.
5. Select the **`main`** branch and click **Save**.
6. Within a minute, your project will be live at `https://YOUR_USERNAME.github.io/smart-ambulance-routing/`.
