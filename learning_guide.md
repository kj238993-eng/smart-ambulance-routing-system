# Smart Ambulance Routing System - A Complete Learning Guide
*(Haldwani Network · Floyd-Warshall Algorithm · Traffic Signal Synchronization)*

Yeh guide aapko is project ke baare me sab kuch **starting se** sikhayegi. Isko padhne ke baad aapko samajh aa jayega ki ye project kaise bana, kaun sa code kyu likha gaya, aur aap ise khud se kaise bana sakte hain.

---

## 📌 Part 1: Graph Theory Aur Core Concept (Hamne Haldwani ko Code me kaise badla?)

Kisi bhi map routing project ko banane se pehle hume real-world roads ko computer ki language me convert karna hota hai. Computer Science me is concept ko **Graph** kehte hain.

### 1. Graph Ke Component
Ek Graph ke do main parts hote hain:
* **Nodes (Vertices / Chauraha):** Graph ke main points ya junction. Humare case me **6 Nodes** hain (Node 0 se Node 5).
* **Edges (Roads / Raste):** Do nodes ko jodne wali lines. Har edge ka apna ek **Weight (Distance)** hota hai.

Humne Haldwani ke network ko is tarah se define kiya:
```
[Node 0: Stn] ------- (4km) ------- [Node 1: Kath]
     |                                    |
   (7km)                                (6km)
     |                                    |
[Node 2: Tikon] ----- (4km) ------- [Node 3: Mukh]
     |                                  /   \
   (5km)                             (3km)  (6km)
     |                                /       \
[Node 4: Sushila (H)] ------ (4km) --      [Node 5: Base (H)]
```

### 2. Traffic Multiplier Concept
Normal cases me GPS shortest path distance ke basis par nikalta hai. Lekin ambulance ke liye **Time** matter karta hai. Traffic ke time par 1 km chalne me 10 minute lag sakte hain! 

Isliye humne **Traffic State Multiplier** design kiya:
* **LOW Traffic:** Cost = Base Distance $\times 1.0$ (Normal Road)
* **MEDIUM Traffic:** Cost = Base Distance $\times 1.5$ (Dheemi gaadiyan)
* **HIGH Traffic:** Cost = Base Distance $\times 2.5$ (Bhaari Jaam)

---

## 📌 Part 2: Floyd-Warshall Algorithm Kaise Kaam Karta Hai?

Shortest path nikalne ke liye humne **Floyd-Warshall Algorithm** ka use kiya hai.

### 1. Floyd-Warshall kyu use kiya?
* **Dijkstra** algorithm ek single source se rasta nikalta hai.
* **Floyd-Warshall** ek dynamic programming algorithm hai jo **All-Pairs Shortest Path** nikalta hai (Yani sabhi points se sabhi points ke beech ka shortest distance).
* Kyunki humari ambulance Node 0, 1, 2, ya 3 me se kisi bhi point par ho sakti hai, aur hospitals Node 4 aur Node 5 hain, to Floyd-Warshall ek hi baar me puri matrix nikal deta hai, jisse program fast query run kar pata hai.

### 2. Algorithm Ki Logic (3 Loops)
Maan lijiye hume Node $i$ se Node $j$ tak jana hai. Algorithm check karta hai ki kya hum direct $i \to j$ jayein, ya beech me kisi aur Node $k$ se hokar jayein (jaise $i \to k \to j$).

```c
for (int k = 0; k < N; k++) {          // Intermediate Node (beech ka rasta)
    for (int i = 0; i < N; i++) {      // Source Node (shuruwati point)
        for (int j = 0; j < N; j++) {  // Destination Node (manzil)
            // Agar i -> k aur k -> j rasta valid hai
            if (dist[i][k] + dist[k][j] < dist[i][j]) {
                dist[i][j] = dist[i][k] + dist[k][j]; // Shortest distance update karein
                next[i][j] = next[i][k];              // Path ka track rakhein
            }
        }
    }
}
```

### 3. Path Reconstruction (`next` Matrix)
Sirf short distance (jaise 8 km) pata hona kafi nahi hai, hume actual rasta print karna hota hai (jaise `0 -> 1 -> 2 -> 4`).
Iske liye hum `next` matrix use karte hain. 
* Agar Node 0 se Node 4 ka sabse chota rasta Node 1 se hokar jata hai, to `next[0][4]` me `1` store hoga.
* Phir hum check karenge `next[1][4]`, isme `2` store hoga.
* Phir `next[2][4]`, isme `4` (Final destination) hoga.
* Is tarah loop chala kar hum rasta reconstruct kar lete hain: `0 -> 1 -> 2 -> 4`.

---

## 📌 Part 3: Web UI Kaise Design Hui? (HTML & CSS)

Web app ka design beautiful and interactive (cyberpunk dark mode) hai. Ise banane ke liye niche di gayi tech techniques use hui hain:

### 1. HTML Layout Structure
Website ko do main panels me divide kiya gaya hai:
```html
<div class="main">
  <!-- Left Panel: Map Screen -->
  <div class="map-panel">
    <svg id="map-svg">...</svg>
  </div>
  
  <!-- Right Panel: Settings and Controls -->
  <div class="right-panel">
    <!-- Traffic controls, Start Node buttons, Results -->
  </div>
</div>
```

### 2. CSS Design Styling
* **Cyberpunk Glow:** CSS variables ke throw colors like Accent Pink (`#e63946`), Mint Green (`#2ec4b6`), aur Dark Blue background (`#070d1a`) use kiye hain.
* **Glow Animation:** CSS animations use kar ke signals ko pulse (`pulse-signal`) aur blink effects diye hain.
* **Grid Layout:** CSS grid use kiya hai taaki desktop me screen split dikhe aur mobile device par auto full screen.

### 3. SVG Map Graphics
Map par junctions aur roads draw karne ke liye code me visual nodes (coordinates $x, y$) set kiye gaye hain:
* `<line id="road-0-1" x1="120" y1="290" x2="230" y2="170" />`: Ye Node 0 ($120, 290$) se Node 1 ($230, 170$) tak line draw karta hai.
* `<circle cx="340" cy="240" r="20" />`: Tikonia Junction ko draw karne ke liye circle.

---

## 📌 Part 4: C Console Implementation vs JavaScript

Donon languages me logic bilkul same hai. Difference bas ye hai ki JavaScript browser me visual effects deta hai, aur C language console me output print karti hai:

| Concept | JavaScript Version | C Version |
| :--- | :--- | :--- |
| **Data Storage** | JS Array Object (`const w = [...]`) | Multi-dimensional Array (`double w[6][6]`) |
| **Infinity** | JS Number Variable (`9999`) | Define constant (`#define INF 9999.0`) |
| **User Input** | Button Clicks / SVG Click Listener | Terminal Keyboard Input (`scanf`) |
| **Output** | DOM HTML manipulation & SVG lines color update | Terminal stdout (`printf`) |

### C Program Ka Execution Flow:
1. **Initialize Matrix:** Matrix ko INF aur zeros se fill karta hai.
2. **Road Input:** 9 roads ke traffic levels 1, 2, ya 3 mangta hai aur use baseline length se multiply karta hai.
3. **Location Selection:** Ambulance kahan se start hogi, uska startNode 0-3 choose karwata hai.
4. **Calculates Floyd-Warshall:** Distance table aur paths compute karta hai.
5. **Compares and Displays Path:** Nearest hospital target (Node 4 ya Node 5) identify karke loop ke through path print karta hai aur synchronized signals green highlight karta hai.

---

## 🚀 Ab Aap Aage Kya Karein?

1. **Es Guide ko padhein:** Samajhne ki koshish karein ki variables, matrix, aur teen loop kaise coordinate kar rahe hain.
2. **C program ko run karke dekhein:** Apne laptop me Terminal ya Code::Blocks open karein, code copy-paste karein aur alag-alag inputs (jaise high traffic on some roads) de kar dekhein ki path kaise dynamically change hota hai.
3. **Dono Versions ko compare karein:** HTML file ke JavaScript part ko dekhne par aapko dikhega ki exact same logic web dynamic update me use ho rahi hai.
