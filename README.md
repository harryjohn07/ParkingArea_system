<div align="center">

<img src="https://capsule-render.vercel.app/api?type=venom&color=0:0f2027,50:203a43,100:2c5364&height=260&section=header&text=EVSU%20Smart%20Campus%20Parking&fontSize=52&fontColor=ffffff&animation=twinkling&fontAlignY=40&desc=Eastern%20Visayas%20State%20University%20%E2%80%A2%20Programming%20in%20C&descAlignY=62&descSize=20" alt="EVSU Smart Campus Parking Management System banner" />

<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=22&pause=1200&color=00D4FF&center=true&vCenter=true&width=720&height=45&lines=Slot+Allocation+%F0%9F%85%BF%EF%B8%8F;CRUD+%26+Insertion+Sort+%F0%9F%93%8A;Slab+Based+Billing+%F0%9F%92%B0;12+Modular+Functions+in+Pure+C" alt="Typing animation" />
</a>

<p>
  <img src="https://img.shields.io/badge/Language-C11-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C" />
  <img src="https://img.shields.io/badge/Design-Modular%20CLI-1f8a70?style=for-the-badge" alt="Modular CLI" />
  <img src="https://img.shields.io/badge/Capacity-10%20Slots-4338ca?style=for-the-badge" alt="10 Slots" />
  <img src="https://img.shields.io/badge/Functions-12-f59e0b?style=for-the-badge" alt="12 Functions" />
</p>
<p>
  <img src="https://img.shields.io/badge/University-EVSU-ef4444?style=flat-square" alt="EVSU" />
  <img src="https://img.shields.io/badge/Program-Information%20Technology-8b5cf6?style=flat-square" alt="Information Technology" />
  <img src="https://img.shields.io/badge/Subject-Programming%20in%20C-0ea5e9?style=flat-square" alt="Subject" />
  <img src="https://img.shields.io/badge/Author-Harry-2ea44f?style=flat-square" alt="Author Harry" />
  <img src="https://img.shields.io/badge/Dependencies-None-brightgreen?style=flat-square" alt="No dependencies" />
  <img src="https://img.shields.io/badge/Warnings-0-success?style=flat-square" alt="Zero warnings" />
</p>

<p>
  <img src="https://skillicons.dev/icons?i=c,linux,bash,git,github,vscode" alt="Tech icons" />
</p>

**[Overview](#-system-overview) · [Features](#-key-features) · [Architecture](#-architecture--design) · [Flows](#-operation-flows) · [Billing](#-billing-slabs--cost-graph) · [Walkthrough](#-code-walkthrough) · [Run It](#-build--execution) · [Roadmap](#-future-scope) · [Author](#-author)**

</div>

---

## 📌 System Overview

> **The problem:** campus parking is tracked manually, with no live view of free slots. Duplicate or wrong entries are easy to make, and hand-calculating fees is slow and error-prone.
>
> **Our solution:** a menu-driven console program in C that allocates slots, tracks vehicles, validates every input and generates a slab-based bill automatically.

<div align="center">

| 🅿️ Parking Slots | 🎛️ Menu Operations | 🧩 Functions | 💵 Fee Slabs | 📄 Source Lines |
| :---: | :---: | :---: | :---: | :---: |
| **10** | **7** | **12** | **3** | **367** |

</div>

### 🔍 At a Glance

| Dimension | Current Implementation | Engineering Purpose |
| :--- | :--- | :--- |
| **Lot Capacity** | `#define MAX_SLOTS 10` → `Slot slots[10]` | One macro controls array size and loop bounds consistently |
| **Slot State** | `slot_no`, `occupied`, `reg_no[20]`, `hours` | Keeps every attribute of a parking bay together in one struct |
| **Lookup Strategy** | Linear scan (`findFreeSlot`, `findVehicle`) | Finds the first open bay, or the active vehicle matching a plate |
| **Input Guardrails** | `scanf` return check + `clearBuffer()` | Stops non-numeric input and leftover `\n` from breaking prompts |
| **Billing Engine** | `calculateFee(actual_hrs)` | Tiered charges computed from **actual** hours, not planned hours |

---

## ✨ Key Features

<table>
<tr>
<td width="50%" valign="top">

### 🚗 Vehicle Entry
Finds the first free slot, checks the plate is not already parked, and stores the planned hours.

`vehicleEntry()`

</td>
<td width="50%" valign="top">

### 🧾 Exit & Billing
Looks up the vehicle, takes actual hours, prints a slab-based receipt and frees the slot.

`vehicleExit()`

</td>
</tr>
<tr>
<td width="50%" valign="top">

### 📊 Live Status
Shows all 10 slots as `OCCUPIED` or `AVAILABLE` with a running count of free spaces.

`displayStatus()`

</td>
<td width="50%" valign="top">

### 🛡️ Safe Input
Every `scanf` is checked, leftover input is flushed, and invalid values are rejected.

`clearBuffer()`

</td>
</tr>
<tr>
<td width="50%" valign="top">

### ✏️ Update Record
Modifies an existing parked vehicle's registration number (with duplicate check) or planned hours.

`updateRecord()`

</td>
<td width="50%" valign="top">

### 🗑️ Delete Record
Locates a parked vehicle, asks for confirmation (`y/n`), and frees the slot without billing.

`deleteRecord()`

</td>
</tr>
<tr>
<td width="50%" valign="top">

### 📶 Sort Records
Sorts parking records using **Insertion Sort** by planned hours, registration number (A–Z), or default slot order.

`sortRecords()`

</td>
<td width="50%" valign="top">

### 🔍 Lookup Helpers
Linearly scans for the first available bay or locates an active vehicle by registration plate.

`findFreeSlot()` · `findVehicle()`

</td>
</tr>
</table>

### 🅿️ Lot Visualisation

Example state after one vehicle (`ABC 1234`) has entered:

| 🚗 **01** | 🟩 **02** | 🟩 **03** | 🟩 **04** | 🟩 **05** |
| :---: | :---: | :---: | :---: | :---: |
| 🟩 **06** | 🟩 **07** | 🟩 **08** | 🟩 **09** | 🟩 **10** |

🚗 Occupied  ·  🟩 Available  ·  **Available Spaces: 9 / 10**

---

## 🏗️ Architecture & Design

### 🧱 Layered View

```mermaid
flowchart TB
    subgraph UI["🎛️ Interface Layer"]
        MAIN["main()<br/>do-while menu + switch"]
    end
    subgraph OPS["⚙️ Operation Layer"]
        ENTRY["vehicleEntry()"]
        STATUS["displayStatus()"]
        UPDATE["updateRecord()"]
        DELETE["deleteRecord()"]
        SORT["sortRecords()"]
        EXIT["vehicleExit()"]
    end
    subgraph HELP["🧰 Helper Layer"]
        FV["findVehicle()"]
        FF["findFreeSlot()"]
        CF["calculateFee()"]
        PB["printBill()"]
        CB["clearBuffer()"]
    end
    subgraph DATA["💾 Data Layer"]
        SLOTS[("Slot slots[10]<br/>slot_no | occupied | reg_no | hours")]
    end

    MAIN --> ENTRY & STATUS & UPDATE & DELETE & SORT & EXIT
    ENTRY --> FF & FV & CB
    UPDATE --> FV & CB
    DELETE --> FV & CB
    SORT --> STATUS & CB
    EXIT --> FV & PB & CB
    PB --> CF
    ENTRY & STATUS & UPDATE & DELETE & SORT & EXIT --> SLOTS

    style UI fill:#e0f2fe,stroke:#0284c7,stroke-width:2px,color:#0c4a6e
    style OPS fill:#dcfce7,stroke:#16a34a,stroke-width:2px,color:#14532d
    style HELP fill:#fef3c7,stroke:#d97706,stroke-width:2px,color:#78350f
    style DATA fill:#ede9fe,stroke:#7c3aed,stroke-width:2px,color:#3b0764
```

### 🧬 Data Model

```mermaid
classDiagram
    class Slot {
        +int slot_no
        +int occupied
        +char reg_no[20]
        +int hours
    }
    class Operations {
        +vehicleEntry(slots, size)
        +displayStatus(slots, size)
        +updateRecord(slots, size)
        +deleteRecord(slots, size)
        +sortRecords(slots, size)
        +vehicleExit(slots, size)
    }
    class Helpers {
        +findFreeSlot(slots, size) int
        +findVehicle(slots, size, reg) int
        +calculateFee(hrs) int
        +printBill(slot_no, reg, planned, actual)
        +clearBuffer()
    }
    Operations --> Slot : reads and writes
    Operations ..> Helpers : uses
    Helpers --> Slot : searches
```

### 🔁 Slot State Machine

```mermaid
stateDiagram-v2
    direction LR
    [*] --> AVAILABLE : main() init
    AVAILABLE --> OCCUPIED : vehicleEntry() succeeds
    OCCUPIED --> AVAILABLE : vehicleExit() or deleteRecord() completes

    AVAILABLE : 🟩 AVAILABLE
    AVAILABLE : occupied = 0
    AVAILABLE : counted in free_count
    OCCUPIED : 🚗 OCCUPIED
    OCCUPIED : occupied = 1
    OCCUPIED : matched by findVehicle via strcmp
```

### 🧠 C Concepts Used

```mermaid
mindmap
  root((C Concepts))
    struct and typedef
      Slot groups 4 fields
    Arrays
      Slot array of 10 slots
      reg_no char array of 20
    Functions
      12 modular functions
      arrays passed by reference
    Strings
      strcmp to search
      strcpy to store
    Loops
      for to scan slots
      do-while for menu
    Conditionals
      if else chains for slabs
      switch for menu
    Input Validation
      scanf return value
      range checks
      clearBuffer
    Macro
      MAX_SLOTS 10
```

---

## 🔀 Operation Flows

### 🧭 Master Program Flow

```mermaid
flowchart TD
    START(["▶ main() starts<br/>Initialise 10 empty slots"]) --> MENU["Display menu<br/>1 Entry · 2 Status · 3 Update · 4 Delete · 5 Sort · 6 Exit · 7 Quit"]
    MENU --> CHK{"scanf returns 1 ?"}
    CHK -- "No" --> BAD["Invalid input<br/>clearBuffer()"] --> MENU
    CHK -- "Yes" --> SW{"switch choice"}

    SW -- "1" --> E["vehicleEntry()"] --> MENU
    SW -- "2" --> S["displayStatus()"] --> MENU
    SW -- "3" --> U["updateRecord()"] --> MENU
    SW -- "4" --> D["deleteRecord()"] --> MENU
    SW -- "5" --> SR["sortRecords()"] --> MENU
    SW -- "6" --> X["vehicleExit()"] --> MENU
    SW -- "7" --> END(["⏹ Goodbye<br/>return 0"])
    SW -- "other" --> DEF["Invalid choice message"] --> MENU

    style START fill:#1f8a70,stroke:#0b4f3f,color:#fff
    style END fill:#b91c1c,stroke:#7f1d1d,color:#fff
    style E fill:#2563eb,stroke:#1e3a8a,color:#fff
    style S fill:#0891b2,stroke:#155e75,color:#fff
    style U fill:#d97706,stroke:#78350f,color:#fff
    style D fill:#dc2626,stroke:#7f1d1d,color:#fff
    style SR fill:#059669,stroke:#064e3b,color:#fff
    style X fill:#7c3aed,stroke:#4c1d95,color:#fff
```

### 🚗 Entry Sequence

```mermaid
sequenceDiagram
    autonumber
    actor U as Guard
    participant M as main()
    participant E as vehicleEntry()
    participant F as findFreeSlot()
    participant V as findVehicle()
    participant S as Slot array

    U->>M: choice = 1
    M->>E: vehicleEntry(slots, 10)
    E->>F: find first free slot
    F-->>E: idx
    alt idx == -1
        E-->>U: Parking lot is FULL
    else idx is valid
        E->>U: Ask registration number
        U-->>E: ABC 1234
        E->>V: duplicate check
        alt already parked
            V-->>E: index found
            E-->>U: Error already parked
        else new vehicle
            V-->>E: -1
            E->>U: Ask planned hours 1 to 24
            U-->>E: 3
            E->>S: occupied=1, strcpy plate, hours=3
            E-->>U: Success assigned to Slot
        end
    end
```

### 🧾 Exit & Billing Sequence

```mermaid
sequenceDiagram
    autonumber
    actor U as Guard
    participant X as vehicleExit()
    participant V as findVehicle()
    participant P as printBill()
    participant C as calculateFee()
    participant S as Slot array

    U->>X: choice = 6
    X->>U: Ask registration number
    U-->>X: ABC 1234
    X->>V: locate vehicle
    alt not found
        V-->>X: -1
        X-->>U: Vehicle not found, no bill
    else found
        V-->>X: idx
        X->>U: Ask actual hours 1 to 48
        U-->>X: 5
        X->>P: printBill(slot, plate, planned, actual)
        P->>C: calculateFee(5)
        C-->>P: Php. 140
        P-->>U: Receipt printed
        X->>S: occupied=0, plate cleared, hours=0
    end
```

### 🛡️ Input Validation Funnel

```mermaid
flowchart LR
    IN(["⌨️ User input"]) --> A{"scanf == 1 ?"}
    A -- "No" --> R1["❌ Reject<br/>clearBuffer()"]
    A -- "Yes" --> B{"Within allowed range ?"}
    B -- "No" --> R2["❌ Reject<br/>clearBuffer()"]
    B -- "Yes" --> C["🧹 clearBuffer()<br/>remove leftover newline"]
    C --> OK(["✅ Safe to use"])

    style IN fill:#0ea5e9,stroke:#075985,color:#fff
    style OK fill:#16a34a,stroke:#14532d,color:#fff
    style R1 fill:#dc2626,stroke:#7f1d1d,color:#fff
    style R2 fill:#dc2626,stroke:#7f1d1d,color:#fff
```

### 🧍 User Journey

```mermaid
journey
    title A vehicle's visit to campus parking
    section Entry
      Guard selects Vehicle Entry: 5: Guard
      Plate checked for duplicates: 4: System
      First free slot assigned: 5: System
    section While Parked
      Live status board shows slot: 4: Guard, System
    section Exit
      Actual hours entered: 4: Guard
      Slab fee calculated: 5: System
      Receipt printed and slot freed: 5: System, Guard
```

---

## 💰 Billing Slabs & Cost Graph

### 🌳 Decision Tree (`calculateFee`)

```mermaid
flowchart LR
    H(["hrs parked"]) --> A{"hrs ≤ 0 ?"}
    A -- "Yes" --> F0["Php. 0"]
    A -- "No" --> B{"hrs == 1 ?"}
    B -- "Yes" --> F1["Php. 10"]
    B -- "No" --> C{"hrs ≤ 4 ?"}
    C -- "Yes" --> F2["Php. 60<br/>10 + 50"]
    C -- "No" --> F3["Php. 60 + (hrs − 4) × 80"]

    style F0 fill:#6b7280,stroke:#374151,color:#fff
    style F1 fill:#16a34a,stroke:#14532d,color:#fff
    style F2 fill:#2563eb,stroke:#1e3a8a,color:#fff
    style F3 fill:#dc2626,stroke:#7f1d1d,color:#fff
```

### 📋 Rate Rules

| Parked Duration | Rule | Formula | Fee |
| :--- | :--- | :--- | :---: |
| `hrs <= 0` | Non-positive fallback | `0` | **Php. 0** |
| `hrs == 1` | Flat first-hour charge | `10` | **Php. 10** |
| `2 <= hrs <= 4` | Php. 10 (1st hr) + Php. 50 (hours 2–4) | `10 + 50` | **Php. 60** |
| `hrs > 4` | Php. 60 + Php. 80 per extra hour | `10 + 50 + (hrs - 4) * 80` | **Php. 60 + 80/extra hr** |

> 🧮 **Example:** 6 hrs = 60 + 2 × 80 = **Php. 220**

### 📈 Cost Progression (1 to 10 Hours)

```mermaid
%%{init: {"themeVariables": {"xyChart": {"plotColorPalette": "#3b82f6, #ef4444"}}}}%%
xychart-beta
    title "Parking Fee by Actual Hours Parked"
    x-axis "Actual Hours Parked" [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
    y-axis "Total Fee (Php.)" 0 --> 600
    bar [10, 60, 60, 60, 140, 220, 300, 380, 460, 540]
    line [10, 60, 60, 60, 140, 220, 300, 380, 460, 540]
```

<div align="center">

| Hours | Fee (Php.) | Visual | Slab |
| :---: | :---: | :--- | :---: |
| 1 | 10 | `█` | 🟢 Flat |
| 2 | 60 | `███` | 🔵 Plateau |
| 3 | 60 | `███` | 🔵 Plateau |
| 4 | 60 | `███` | 🔵 Plateau |
| 5 | 140 | `███████` | 🔴 Overstay |
| 6 | 220 | `███████████` | 🔴 Overstay |
| 7 | 300 | `███████████████` | 🔴 Overstay |
| 8 | 380 | `███████████████████` | 🔴 Overstay |
| 9 | 460 | `███████████████████████` | 🔴 Overstay |
| 10 | 540 | `███████████████████████████` | 🔴 Overstay |

</div>

- 🔵 **Flat plateau (hours 2–4):** staying 2, 3 or 4 hours all cost the same Php. 60.
- 🔴 **Steep overstay slope (> 4 hours):** every hour past hour 4 adds Php. 80, which discourages long overstays.

---

## 🛡️ Edge Cases & Guardrails

| Scenario | Guardrail | Lines | Outcome |
| :--- | :--- | :---: | :--- |
| 🚫 **Lot is full** | `findFreeSlot()` returns `-1` | `L70–73` | Entry stops with a FULL message |
| 👯 **Duplicate plate** | `findVehicle()` returns `!= -1` | `L83–86` | Same vehicle cannot park twice |
| 🔢 **Bad menu input** | `scanf("%d", &choice) != 1` | `L169–173` | Letters are flushed, menu repeats |
| ⏱️ **Bad hours** | Entry `1–24`, exit `1–48` | `L89`, `L136` | Invalid values rejected, nothing saved |
| 🔎 **Unknown vehicle** | `findVehicle()` returns `-1` on exit | `L130–133` | Exit says not found, no bill |
| 🧹 **Stale input** | `clearBuffer()` after every read | `L13–17` | Leftover newline never corrupts next prompt |

### 🧪 Test Matrix

| # | Action | Input | Expected Result |
| :-: | :--- | :--- | :--- |
| 1 | Entry | `ABC 1234`, `3` | Assigned to Slot 1 |
| 2 | Entry (duplicate) | `ABC 1234` | `Error: ... already parked inside!` |
| 3 | Entry (bad hours) | `HAB 5678`, `30` | `Invalid duration!` and nothing saved |
| 4 | Menu | `abc` | `Invalid input! Please enter a number (1-7).` |
| 5 | Exit (unknown) | `XYZ 0000` | `Vehicle ... not found in parking lot.` |
| 6 | Exit | `ABC 1234`, `5` | Receipt with **Php. 140**, slot freed |
| 7 | Entry (11th vehicle) | any | `Parking lot is FULL!` |

---

## 📖 Code Walkthrough

Each function in `main.c`, with line numbers matching the source file.

```mermaid
pie showData
    title Source Lines by Section (367 lines of code)
    "Headers, macro, struct" : 11
    "clearBuffer" : 5
    "calculateFee" : 12
    "displayStatus" : 14
    "Search helpers" : 17
    "vehicleEntry" : 36
    "printBill" : 14
    "vehicleExit" : 32
    "updateRecord" : 65
    "deleteRecord" : 38
    "sortRecords" : 54
    "main" : 58
```

| Lines | Section | What it does |
| :---: | :--- | :--- |
| `1–11` | Headers, macro, `Slot` struct | `stdio.h` and `string.h`, `MAX_SLOTS = 10`, one struct bundles each slot's data |
| `13–17` | `clearBuffer()` | Discards characters until `\n` or `EOF` so leftover Enter never breaks the next read |
| `19–30` | `calculateFee()` | Early-return slab billing: 0 / 10 / 60 / 60 + 80 per extra hour |
| `32–45` | `displayStatus()` | Loops all slots, prints OCCUPIED or AVAILABLE, counts free spaces |
| `47–63` | `findVehicle()` / `findFreeSlot()` | Linear searches that return an index or `-1` |
| `65–100` | `vehicleEntry()` | Full-lot check, safe plate read, duplicate check, hours validation, commit |
| `102–115` | `printBill()` | Computes fee on **actual** hours and prints the receipt |
| `117–148` | `vehicleExit()` | Read plate, locate vehicle, read actual hours, bill, reset slot |
| `150–214` | `updateRecord()` | Locates a parked vehicle and updates its registration number (with duplicate check) or planned hours |
| `216–253` | `deleteRecord()` | Locates a parked vehicle, confirms with `(y/n)`, and frees the slot without billing |
| `255–308` | `sortRecords()` | Sorts records via **Insertion Sort** by planned hours, registration number (A–Z), or default slot order |
| `310–367` | `main()` | Initialises the 10 slots, runs the `do-while` menu (options 1–7) with a `switch` |

<details>
<summary><b>🧮 calculateFee(), the billing engine (click to expand)</b></summary>

```c
int calculateFee(int hrs) {
    if (hrs <= 0) {
        return 0;
    }
    if (hrs == 1) {
        return 10;
    }
    if (hrs <= 4) {
        return 10 + 50;
    }
    return 10 + 50 + (hrs - 4) * 80;
}
```

**Why it matters:** early returns make each slab a separate, easy-to-read case with no `else` needed.

</details>

<details>
<summary><b>🧹 clearBuffer(), the input guard (click to expand)</b></summary>

```c
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
```

**Why it matters:** after `scanf("%d")` the Enter key (`\n`) stays in the buffer and would corrupt the next read. `c` is an `int` so it can also hold `EOF`.

</details>

<details>
<summary><b>🔍 Safe plate reading pattern (click to expand)</b></summary>

```c
printf("Enter vehicle registration number: ");
if (scanf(" %19[^\n]", reg) != 1) {
    clearBuffer();
    printf("Invalid vehicle number!\n");
    return;
}
clearBuffer();
```

`" %19[^\n]"` skips leading whitespace and reads up to **19 characters including spaces**, leaving room for the `'\0'` terminator in `char reg[20]`.

</details>

<details>
<summary><b>✏️ updateRecord(), modifying parked vehicle details (click to expand)</b></summary>

- Looks up the vehicle by registration number using `findVehicle()`.
- Prompts the user to update either:
  1. **Registration Number** — checks for duplicates via `findVehicle()` before overwriting `slots[idx].reg_no`.
  2. **Planned Parking Hours** — validates that the new duration is between `1` and `24` hours.

</details>

<details>
<summary><b>🗑️ deleteRecord(), removing a record with confirmation (click to expand)</b></summary>

- Looks up the vehicle by registration number using `findVehicle()`.
- Displays the matching slot details and asks for confirmation (`y/n`).
- On `y`/`Y`, resets `occupied = 0`, `reg_no[0] = '\0'`, and `hours = 0` without generating a bill.

</details>

<details>
<summary><b>📶 sortRecords(), Insertion Sort on parking slots (click to expand)</b></summary>

Uses **Insertion Sort** to reorder the `slots` array in place based on the user's choice:
1. **Planned Hours (Shortest to Longest)** — places occupied slots first, ordered by `hours` ascending.
2. **Registration Number (A–Z)** — places occupied slots first, ordered lexicographically via `strcmp()`.
3. **Restore Default Slot Order (1 to 10)** — sorts all slots back by `slot_no` ascending.

Calls `displayStatus()` immediately after sorting to show the updated table.

</details>

---

## 📁 Repository Structure

```text
Evsu_park_System/
├── main.c       # Complete C source (struct, helpers, CRUD, insertion sort, billing, menu loop)
└── README.md    # Project documentation
```

---

## ⚙️ Build & Execution

### Compile & Run

```bash
gcc -Wall -Wextra -std=c11 -o smart_parking main.c
./smart_parking
```

> 💡 **Windows (MinGW):** `gcc -Wall -Wextra -std=c11 -o smart_parking.exe main.c` then `smart_parking.exe`

### 🖥️ Sample Terminal Session

```text
=== Smart Campus Parking System ===
1. Vehicle Entry (Create)
2. View Parking Status (Read)
3. Update Vehicle Record (Update)
4. Delete Vehicle Record (Delete)
5. Sort Records (Insertion Sort)
6. Vehicle Exit & Generate Bill
7. Exit System
Enter your choice: 1
Enter vehicle registration number: ABC 1234
Enter expected parking duration in hours (1-24): 3
Success: Vehicle 'ABC 1234' assigned to Slot 1.

=== Smart Campus Parking System ===
Enter your choice: 2

--- Campus Parking Status ---
Slot  1: OCCUPIED | Vehicle: ABC 1234   | Planned: 3 hr(s)
Slot  2: AVAILABLE
Slot  3: AVAILABLE
  ...
Slot 10: AVAILABLE
Available Spaces: 9 / 10

=== Smart Campus Parking System ===
Enter your choice: 6
Enter vehicle registration number for exit: ABC 1234
Enter actual parked hours (1-48): 5

========================================
       CAMPUS PARKING BILL RECEIPT      
========================================
Slot Number      : 1
Vehicle Number   : ABC 1234
Planned Hours    : 3 hr(s)
Actual Hours     : 5 hr(s)
Slab Rates       : 1st hr Php.10 | Next 3 hrs Php.50 | >4 hrs Php.80/hr
----------------------------------------
Total Payable    : Php. 140
========================================
```

<div align="center">

| 1️⃣ Entry | 2️⃣ Status | 3️⃣ Exit |
| :---: | :---: | :---: |
| Slot 1 assigned to the first free space | Slot 1 shows OCCUPIED, 9 of 10 free | 5 hrs = 60 + 1 × 80 = **Php. 140**, slot freed |

</div>

---

## 🚀 Future Scope

```mermaid
timeline
    title Roadmap
    Phase 1 : File handling : Save and reload records so data survives a restart
    Phase 2 : Real timestamps : Use time.h to compute parked hours automatically
    Phase 3 : Dynamic slots : Use malloc to resize the lot at runtime
    Phase 4 : Vehicle types : Separate rates for two-wheelers and four-wheelers
    Phase 5 : Reports : Daily revenue and occupancy summary
    Phase 6 : GUI and QR : Gate scanning and a graphical dashboard
```

- [ ] 💾 **File handling**: save and reload records so data survives a restart
- [ ] ⏰ **Real timestamps**: use `<time.h>` to compute parked hours automatically
- [ ] 📐 **Dynamic slots**: use `malloc` to resize the lot at runtime
- [ ] 🏍️ **Vehicle types**: separate rates for two-wheelers and four-wheelers
- [ ] 📊 **Reports**: daily revenue and occupancy summary
- [ ] 📷 **GUI / QR**: gate scanning and a graphical dashboard

---

## 🏁 Conclusion

- ✅ Modular C program: **12 functions, one `Slot` struct, 10 slots**
- ✅ Automates **entry, live status, update, delete, insertion sort, and slab billing**
- ✅ Robust input handling on **every** user entry

---

## 👤 Author

<div align="center">

<a href="https://github.com/harryjohn07">
  <img src="https://img.shields.io/badge/Harry-@harryjohn07-2563eb?style=for-the-badge&logo=github&logoColor=white" alt="Harry (@harryjohn07)" />
</a>

**Eastern Visayas State University (EVSU)**  ·  **Information Technology**  ·  **Data Structures and Alogorithm**  
**Project:** EVSU Smart Campus Parking Management System (`Evsu_park_System`)

<img src="https://img.shields.io/badge/Built%20with-C%20%E2%9D%A4-00599C?style=for-the-badge&logo=c&logoColor=white" alt="Built with C" />

⭐ If you found this project useful, consider giving it a star!

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:2c5364,50:203a43,100:0f2027&height=120&section=footer" alt="footer" />

</div>

