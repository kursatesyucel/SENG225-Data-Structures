# Circular Queue in C

**Data Structures — Laboratory Lecture**

## Learning objectives

- Understand FIFO, `front`, and `rear`.
    
- Distinguish linear queues from circular queues.
    
- Trace insertion, deletion, peek, and display operations.
    
- Understand overflow, underflow, wrap-around, and time complexity.
    

---

## 1. What is a Queue?

A queue is a linear data structure that follows **FIFO (First In, First Out)**. The first element inserted is the first element removed.

Think of customers waiting at a supermarket checkout: new customers join the back, while the customer at the front is served first.

```mermaid
flowchart LR
    A[10] --> OUT[Dequeue]
    A --- B[20] --- C[30] --- D[40]
    IN[Enqueue] --> D
    F[FRONT] --> A
    R[REAR] --> D
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a
    class A,F front
    class D,R rear
```

|   |   |   |
|---|---|---|
|Operation|Alternative name|Purpose|
|Insert|Enqueue|Add an element to the back|
|Delete|Dequeue|Remove the first element|
|Peek|Front|Read the first element without removing it|
|Display|Traverse|Print all valid elements in FIFO order|

## 2. Linear Queue vs. Circular Queue

A **linear queue** moves through a fixed-size array from left to right. In a simple implementation that does not shift elements, insertion stops when the rear reaches the final index, even if earlier positions have become free.

A **circular queue** uses the same FIFO rule, but treats the last array index as logically connected to index 0.

### Why do we need circular queues?

Imagine a five-slot queue after inserting 10, 20, 30, 40 and 50, then removing 10 and 20.

```mermaid
flowchart LR
    Q0["Index 0<br/>Free"]
    Q1["Index 1<br/>Free"]
    Q2["Index 2<br/>30<br/>FRONT"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50<br/>REAR"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 unused
    class Q1 unused
    class Q2 front
    class Q3 active
    class Q4 rear
```

**Front = 2 · Rear = 4**

A simple linear queue cannot insert 60: the rear is already at index 4. This is **false overflow** because two positions are actually available.

A circular queue can reuse index 0:

```mermaid
flowchart LR
    Q0["Index 0<br/>60<br/>REAR"]
    Q1["Index 1<br/>Free"]
    Q2["Index 2<br/>30<br/>FRONT"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    Q4 -. Wrap-around .-> Q0
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 rear
    class Q1 unused
    class Q2 front
    class Q3 active
    class Q4 active
```

**Front = 2 · Rear = 0**

Logical order: **30 → 40 → 50 → 60**. No existing element was shifted.

|   |   |   |
|---|---|---|
|Feature|Simple linear queue|Circular queue|
|Ordering|FIFO|FIFO|
|Index movement|Forward only until the end|Wraps from last index to 0|
|Reuses freed slots at the beginning|Not without shifting or resetting|Yes|
|False overflow|Possible|Avoided|
|Typical use|Basic queue demonstrations|Fixed-size buffers, scheduling, streaming|

> [!important] Both are FIFO queues Circular does not mean that elements rotate. Only the indices wrap around.

---

## 3. Understanding `front` and `rear`

```c
#define MAX 5
int queue[MAX];
int front = -1, rear = -1;
```

`front` **is the index of the first valid element.** `rear` **is the index of the last valid element.** Neither variable stores the element itself, and neither is a C pointer.

For example, if `front = 2` and `queue[2] = 30`, the first element is 30, not 2.

### Step 0 — Empty queue

```mermaid
flowchart LR
    Q0["Index 0<br/>Free"]
    Q1["Index 1<br/>Free"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>Free"]
    Q4["Index 4<br/>Free"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 unused
    class Q1 unused
    class Q2 unused
    class Q3 unused
    class Q4 unused
```

**Front = -1 · Rear = -1**

`-1` is a special marker for an empty queue. Index 0 is a valid array position, so it cannot represent emptiness in this implementation. The global array is initially zero-initialized in C; dashes in these diagrams mean logically unused slots, not literal stored values.

### Step 1 — Insert 10

```c
front = rear = 0;
queue[rear] = 10;
```

```mermaid
flowchart LR
    Q0["Index 0<br/>10<br/>FRONT + REAR"]
    Q1["Index 1<br/>Free"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>Free"]
    Q4["Index 4<br/>Free"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 both
    class Q1 unused
    class Q2 unused
    class Q3 unused
    class Q4 unused
```

**Front = 0 · Rear = 0**

10 is both the first and last element. Therefore, both indices are 0.

### Step 2 — Insert 20

```c
rear++;
queue[rear] = 20;
```

```mermaid
flowchart LR
    Q0["Index 0<br/>10<br/>FRONT"]
    Q1["Index 1<br/>20<br/>REAR"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>Free"]
    Q4["Index 4<br/>Free"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 front
    class Q1 rear
    class Q2 unused
    class Q3 unused
    class Q4 unused
```

**Front = 0 · Rear = 1**

The first element is still 10, so `front` does not change. The last element is now 20, so `rear` increases.

### Step 3 — Insert 30, 40, 50

```mermaid
flowchart LR
    Q0["Index 0<br/>10<br/>FRONT"]
    Q1["Index 1<br/>20"]
    Q2["Index 2<br/>30"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50<br/>REAR"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 front
    class Q1 active
    class Q2 active
    class Q3 active
    class Q4 rear
```

**Front = 0 · Rear = 4**

The queue is full. A further insertion must be rejected.

### Step 4 — Delete 10

```c
val = queue[front];
front++;
```

```mermaid
flowchart LR
    Q0["Index 0<br/>10 (stale)"]
    Q1["Index 1<br/>20<br/>FRONT"]
    Q2["Index 2<br/>30"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50<br/>REAR"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 unused
    class Q1 front
    class Q2 active
    class Q3 active
    class Q4 rear
```

**Front = 1 · Rear = 4**

**Logical queue:** 20 → 30 → 40 → 50

**Deletion does not physically erase the stored value.** It changes the index of the first valid element. The label “stale” indicates values that are no longer part of the queue. No array elements need to be shifted.

### Step 5 — Delete 20

```mermaid
flowchart LR
    Q0["Index 0<br/>10 (stale)"]
    Q1["Index 1<br/>20 (stale)"]
    Q2["Index 2<br/>30<br/>FRONT"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50<br/>REAR"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 unused
    class Q1 unused
    class Q2 front
    class Q3 active
    class Q4 rear
```

**Front = 2 · Rear = 4**

**Logical queue:** 30 → 40 → 50

|   |   |
|---|---|
|Operation|Normal index change|
|Insert|`rear++`|
|Delete|`front++`|
|Peek|Neither|
|Display|Neither|

Exceptions: first insertion sets both indices to 0; deletion of the last element sets both to -1; circular movement wraps an index back to 0.

---

## 4. Tracing Circular Queue Wrap-around

A simple linear queue cannot reuse the free positions at the beginning when `rear` reaches the final array index. This is sometimes called false overflow.

A circular queue solves this by allowing the indices to return to the beginning of the array.

### Step 6 — Insert 60

The previous state is `front = 2`, `rear = 4`. Incrementing `rear` normally would produce 5, which is outside the array. Instead, set `rear = 0`.

```c
rear = 0;
queue[rear] = 60;
```

```mermaid
flowchart LR
    Q0["Index 0<br/>60<br/>REAR"]
    Q1["Index 1<br/>20 (stale)"]
    Q2["Index 2<br/>30<br/>FRONT"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    Q4 -. Wrap-around .-> Q0
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 rear
    class Q1 unused
    class Q2 front
    class Q3 active
    class Q4 active
```

**Front = 2 · Rear = 0**

**Logical queue:** 30 → 40 → 50 → 60

```mermaid
flowchart LR
    A["Index 0: 60 — REAR"] --> B["Index 1: free"] --> C["Index 2: 30 — FRONT"] --> D["Index 3: 40"] --> E["Index 4: 50"] --> A
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a
    class C front
    class A rear
    style B stroke-dasharray: 5 5
```

Although 60 is physically stored at index 0, it is logically the last element. The array itself is not circular; **the indices move circularly**.

### Step 7 — Insert 70

```mermaid
flowchart LR
    Q0["Index 0<br/>60"]
    Q1["Index 1<br/>70<br/>REAR"]
    Q2["Index 2<br/>30<br/>FRONT"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 active
    class Q1 rear
    class Q2 front
    class Q3 active
    class Q4 active
```

**Front = 2 · Rear = 1**

**Logical queue:** 30 → 40 → 50 → 60 → 70

The queue is full again. If `rear` moved to 2, it would overwrite the first valid element, 30.

---

## 5. Empty, Full and Single-Element Conditions

|   |   |
|---|---|
|Condition|Meaning|
|`front == -1 && rear == -1`|Empty queue|
|`front == rear` (nonempty)|Exactly one element|
|`front == 0 && rear == MAX-1`|Full queue, without wrap-around|
|`rear == front-1`|Full queue, after wrap-around|

**Full without wrap-around**

```mermaid
flowchart LR
    Q0["Index 0<br/>10<br/>FRONT"]
    Q1["Index 1<br/>20"]
    Q2["Index 2<br/>30"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50<br/>REAR"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 front
    class Q1 active
    class Q2 active
    class Q3 active
    class Q4 rear
```

**Front = 0 · Rear = 4**

**Full after wrap-around**

```mermaid
flowchart LR
    Q0["Index 0<br/>60"]
    Q1["Index 1<br/>70<br/>REAR"]
    Q2["Index 2<br/>30<br/>FRONT"]
    Q3["Index 3<br/>40"]
    Q4["Index 4<br/>50"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 active
    class Q1 rear
    class Q2 front
    class Q3 active
    class Q4 active
```

**Front = 2 · Rear = 1**

The second full condition works because the next position after `rear` is already occupied by `front`.

> [!IMPORTANT] `front > rear` is a valid circular queue state, not an error. It indicates that the logical queue crosses the end of the array.

---

## 6. Original C implementation

The following is the supplied lab implementation, with formatting adjusted for readability.

```c
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;
void insert(void);
int delete_element(void);
int peek(void);
void display(void);

int main()
{
    int option, val;
    system("cls");
    do
    {
        printf("\n ***** MAIN MENU *****");
        printf("\n 1. Insert an element");
        printf("\n 2. Delete an element");
        printf("\n 3. Peek");
        printf("\n 4. Display the queue");
        printf("\n 5. EXIT");
        printf("\n Enter your option : ");
        scanf("%d", &option);
        switch(option)
        {
            case 1:
                insert();
                break;
            case 2:
                val = delete_element();
                if(val != -1)
                    printf("\n The number deleted is : %d", val);
                break;
            case 3:
                val = peek();
                if(val != -1)
                    printf("\n The first value in queue is : %d", val);
                break;
            case 4:
                display();
                break;
        }
    } while(option != 5);
    getch();
    return 0;
}

void insert()
{
    int num;
    printf("\n Enter the number to be inserted in the queue : ");
    scanf("%d", &num);
    if((front == 0 && rear == MAX-1) || (rear == front-1))
        printf("\n OVERFLOW");
    else if(front == -1 && rear == -1)
    {
        front = rear = 0;
        queue[rear] = num;
    }
    else if(rear == MAX-1 && front != 0)
    {
        rear = 0;
        queue[rear] = num;
    }
    else
    {
        rear++;
        queue[rear] = num;
    }
}

int delete_element()
{
    int val;
    if(front == -1 && rear == -1)
    {
        printf("\n UNDERFLOW");
        return -1;
    }
    val = queue[front];
    if(front == rear)
        front = rear = -1;
    else
    {
        if(front == MAX-1)
            front = 0;
        else
            front++;
    }
    return val;
}

int peek()
{
    if(front == -1 && rear == -1)
    {
        printf("\n QUEUE IS EMPTY");
        return -1;
    }
    else
        return queue[front];
}

void display()
{
    int i;
    printf("\n");
    if(front == -1 && rear == -1)
        printf("\n QUEUE IS EMPTY");
    else
    {
        if(front < rear)
        {
            for(i = front; i <= rear; i++)
                printf("\t %d", queue[i]);
        }
        else if(front == rear)
            printf("\t %d", queue[front]);
        else
        {
            for(i = front; i < MAX; i++)
                printf("\t %d", queue[i]);
            for(i = 0; i <= rear; i++)
                printf("\t %d", queue[i]);
        }
    }
}
```

## 7. Header files and main function

|   |   |
|---|---|
|Statement|Purpose|
|`#include <stdio.h>`|Provides `printf()` and `scanf()`|
|`#include <conio.h>`|Provides `getch()` on compatible compilers|
|`#include <stdlib.h>`|Declares `system()`|
|`#define MAX 5`|Defines the queue capacity|
|Function prototypes|Declare functions before their use in `main()`|

The `do-while` loop displays the menu at least once. `switch` chooses the operation; `break` prevents fall-through to the next case. Option 5 terminates the loop. `val` stores the result of deletion or peek.

```mermaid
flowchart TD
    A[Start] --> B[Display menu and read option]
    B --> C{Option}
    C -->|1| D[Insert]
    C -->|2| E[Delete]
    C -->|3| F[Peek]
    C -->|4| G[Display]
    C -->|5| H[Exit]
    C -->|Other| B
    D --> B
    E --> B
    F --> B
    G --> B
```

## 8. Insert — Enqueue

The insertion function reads a number and considers four cases in order.

```mermaid
flowchart TD
    A[Read number] --> B{Queue full?}
    B -->|Yes| C[Print OVERFLOW]
    B -->|No| D{Queue empty?}
    D -->|Yes| E[Set front and rear to 0]
    D -->|No| F{Rear at final index?}
    F -->|Yes| G[Set rear to 0]
    F -->|No| H[Increment rear]
    E --> I[Store number at queue rear]
    G --> I
    H --> I
```

### Case 1 — Overflow

```c
if((front == 0 && rear == MAX-1) || (rear == front-1))
    printf("\n OVERFLOW");
```

Reject insertion if all positions are occupied. `||` means logical OR; `&&` means logical AND.

### Case 2 — First insertion

```c
else if(front == -1 && rear == -1)
{
    front = rear = 0;
    queue[rear] = num;
}
```

Both indices point to the only element.

### Case 3 — Wrap-around

```c
else if(rear == MAX-1 && front != 0)
{
    rear = 0;
    queue[rear] = num;
}
```

The earlier full and empty checks have already been performed. The rear index can safely return to 0.

### Case 4 — Normal insertion

```c
else
{
    rear++;
    queue[rear] = num;
}
```

Move rear to the next position and store the number there.

## 9. Delete — Dequeue

```mermaid
flowchart TD
    A[Delete requested] --> B{Queue empty?}
    B -->|Yes| C[Print UNDERFLOW and return -1]
    B -->|No| D[Save queue front in val]
    D --> E{Front equals rear?}
    E -->|Yes| F[Set both indices to -1]
    E -->|No| G{Front at final index?}
    G -->|Yes| H[Set front to 0]
    G -->|No| I[Increment front]
    F --> J[Return val]
    H --> J
    I --> J
```

|   |   |
|---|---|
|Case|Action|
|Empty|Print UNDERFLOW and return -1|
|One element|Save value; reset both indices to -1|
|Front at final index|Save value; wrap front to 0|
|Normal deletion|Save value; increment front|

The value is saved before changing `front`:

```c
val = queue[front];
```

### Front wrap-around example

**Before deletion**

```mermaid
flowchart LR
    Q0["Index 0<br/>60"]
    Q1["Index 1<br/>70<br/>REAR"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>Free"]
    Q4["Index 4<br/>50<br/>FRONT"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 active
    class Q1 rear
    class Q2 unused
    class Q3 unused
    class Q4 front
```

**Front = 4 · Rear = 1**

Logical queue: 50 → 60 → 70

**After deletion (returns 50)**

```mermaid
flowchart LR
    Q0["Index 0<br/>60<br/>FRONT"]
    Q1["Index 1<br/>70<br/>REAR"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>Free"]
    Q4["Index 4<br/>50 (stale)"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 front
    class Q1 rear
    class Q2 unused
    class Q3 unused
    class Q4 unused
```

**Front = 0 · Rear = 1**

Logical queue: 60 → 70

### Deleting the final element

If `front == rear` and the queue is not empty, exactly one element remains. After deletion, both indices must become -1. The old stored value may remain in the array, but the logical queue is empty.

## 10. Peek

```c
int peek(void)
{
    if(front == -1 && rear == -1)
    {
        printf("\n QUEUE IS EMPTY");
        return -1;
    }
    return queue[front];
}
```

Peek returns the first element without removing it. Neither index changes.

|   |   |   |
|---|---|---|
|Operation|Return value|Remaining queue|
|`peek()`|10|10, 20, 30|
|`peek()`|10|10, 20, 30|
|`delete_element()`|10|20, 30|
|`peek()`|20|20, 30|

## 11. Display — Traversal

### Case 1 — `front < rear`

```mermaid
flowchart LR
    Q0["Index 0<br/>Free"]
    Q1["Index 1<br/>20<br/>FRONT"]
    Q2["Index 2<br/>30"]
    Q3["Index 3<br/>40<br/>REAR"]
    Q4["Index 4<br/>Free"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 unused
    class Q1 front
    class Q2 active
    class Q3 rear
    class Q4 unused
```

**Front = 1 · Rear = 3**

**Output:** 20 30 40

```c
for(i = front; i <= rear; i++)
    printf("\t %d", queue[i]);
```

### Case 2 — `front == rear` (nonempty)

Print just `queue[front]` because there is one valid element.

### Case 3 — `front > rear`

```mermaid
flowchart LR
    Q0["Index 0<br/>60"]
    Q1["Index 1<br/>70<br/>REAR"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>40<br/>FRONT"]
    Q4["Index 4<br/>50"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    Q4 -. Continue at index 0 .-> Q0
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 active
    class Q1 rear
    class Q2 unused
    class Q3 front
    class Q4 active
```

**Front = 3 · Rear = 1**

```mermaid
flowchart LR
    A["40 · index 3"] --> B["50 · index 4"] --> C["60 · index 0"] --> D["70 · index 1"]
    subgraph L1[First loop]
        A
        B
    end
    subgraph L2[Second loop]
        C
        D
    end
```

**Output:** 40 50 60 70

```c
for(i = front; i < MAX; i++)
    printf("\t %d", queue[i]);
for(i = 0; i <= rear; i++)
    printf("\t %d", queue[i]);
```

The first loop visits indices 3 and 4. The second loop visits indices 0 and 1. The order must follow FIFO, not the physical order of the array.

---

## 12. Complete dry run

`Insert(x)` below is notation for selecting menu option 1 and entering x; the actual `insert()` function accepts no arguments.

|   |   |   |   |
|---|---|---|---|
|Operation|Front|Rear|Logical queue / result|
|Start|-1|-1|Empty|
|Insert(10)|0|0|10|
|Insert(20)|0|1|10, 20|
|Insert(30)|0|2|10, 20, 30|
|Insert(40)|0|3|10, 20, 30, 40|
|Insert(50)|0|4|10, 20, 30, 40, 50|
|Insert(60)|0|4|OVERFLOW; unchanged|
|Delete()|1|4|20, 30, 40, 50|
|Delete()|2|4|30, 40, 50|
|Insert(60)|2|0|30, 40, 50, 60|
|Insert(70)|2|1|30, 40, 50, 60, 70|
|Insert(80)|2|1|OVERFLOW; unchanged|
|Peek()|2|1|Returns 30; unchanged|
|Delete()|3|1|40, 50, 60, 70|
|Delete()|4|1|50, 60, 70|
|Delete()|0|1|60, 70|
|Delete()|1|1|70|
|Delete()|-1|-1|Empty|
|Delete()|-1|-1|UNDERFLOW|

## 13. Simplifying with the modulo operator

Instead of explicitly checking whether an index reached the last position, use `%` (remainder):

```c
rear = (rear + 1) % MAX;
front = (front + 1) % MAX;
```

```mermaid
flowchart LR
    A[0] --> B[1] --> C[2] --> D[3] --> E[4] -->|Wrap to 0| A
```

|   |   |   |
|---|---|---|
|Current index|Calculation|Next index|
|0|(0 + 1) % 5|1|
|1|(1 + 1) % 5|2|
|2|(2 + 1) % 5|3|
|3|(3 + 1) % 5|4|
|4|(4 + 1) % 5|0|

The full condition becomes:

```c
if ((rear + 1) % MAX == front)
    printf("OVERFLOW");
```

Keep the special handling for the first insertion and last deletion. Modulo alone does not implement the empty-state convention.

### Simplified display

```c
void display(void)
{
    if (front == -1) {
        printf("QUEUE IS EMPTY\n");
        return;
    }
    int i = front;
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}
```

## 14. Time and space complexity

|   |   |
|---|---|
|Operation|Time complexity|
|Insert|O(1)|
|Delete|O(1)|
|Peek|O(1)|
|Display|O(n)|
|IsEmpty|O(1)|
|IsFull|O(1)|

Here, n is the number of valid elements. Insertion and deletion do not shift elements. Space complexity is O(MAX), or O(1) for the literal fixed capacity of five.

## 15. Limitations of the original code

|   |   |
|---|---|
|Issue|Explanation|
|`conio.h` and `getch()`|Not part of standard C; compiler-dependent|
|`system("cls")`|Windows-specific console command|
|`return -1`|A valid stored integer of -1 is indistinguishable from an error in the caller|
|Unchecked `scanf()`|Invalid input can cause incorrect behavior|
|No `default` case|Invalid menu choices are not reported|

For portability, remove `conio.h`, `getch()` and `system("cls")`. For robust error handling, return a success flag and use an output pointer for the actual value.

```c
int delete_safe(int *value)
{
    if (front == -1)
        return 0;
    *value = queue[front];
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
    return 1;
}
```

This example assumes a valid output pointer supplied by the caller.

---

## 16. Classroom exercise — Predict the indices

```mermaid
flowchart LR
    Q0["Index 0<br/>80<br/>REAR"]
    Q1["Index 1<br/>Free"]
    Q2["Index 2<br/>Free"]
    Q3["Index 3<br/>60<br/>FRONT"]
    Q4["Index 4<br/>70"]
    Q0 --- Q1 --- Q2 --- Q3 --- Q4
    classDef front fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:2px
    classDef rear fill:#dbeafe,stroke:#2563eb,color:#1e3a8a,stroke-width:2px
    classDef both fill:#ede9fe,stroke:#7c3aed,color:#4c1d95,stroke-width:2px
    classDef active fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef unused fill:#f8fafc,stroke:#94a3b8,color:#64748b,stroke-dasharray: 5 4
    class Q0 rear
    class Q1 unused
    class Q2 unused
    class Q3 front
    class Q4 active
```

**Front = 3 · Rear = 0**

1. How many elements are in the queue?
    
2. What does `display()` print?
    
3. What does `peek()` return?
    
4. What are the indices after one deletion?
    
5. After that deletion, insert 90. What are the new indices and logical queue?
    

> [!example]- Answer key
> 
> 1. Three elements.
>     
> 2. 60, 70, 80.
>     
> 3. 60.
>     
> 4. `front = 4`, `rear = 0`.
>     
> 5. `front = 4`, `rear = 1`; logical queue: 70, 80, 90.
>     

## 17. Knowledge check

|   |   |
|---|---|
|Question|Expected answer|
|What principle does a queue follow?|FIFO|
|What do front and rear store?|Array indices|
|What does front = rear = -1 mean?|Empty queue|
|MAX = 5, front = 2, rear = 1: full?|Yes|
|Front = 4, rear = 2: delete once?|Front becomes 0|
|Front = rear = 2: delete once?|Both become -1|
|Front = 3, rear = 1: how many elements?|Four: indices 3, 4, 0, 1|
|Why is deletion O(1)?|No shifting of elements|
|Peek vs. delete?|Peek reads; delete removes|

## 18. Laboratory programming tasks

Implement the following functions using the existing global variables:

```c
int isEmpty(void);
int isFull(void);
int count(void);
void clear(void);
```

Additional challenges: rewrite insertion and deletion using modulo; rewrite display using one loop; handle invalid input and allow -1 as a valid queue element.

> [!tip]- Instructor reference solutions
> 
> ```c
> int isEmpty(void) { return front == -1; }
> int isFull(void) { return (rear + 1) % MAX == front; }
> int count(void) {
>     if (isEmpty()) return 0;
>     return (rear - front + MAX) % MAX + 1;
> }
> void clear(void) { front = rear = -1; }
> ```
> 
> `clear()` resets the logical queue, without physically erasing the array.

## 19. Suggested 50-minute laboratory plan

|   |   |
|---|---|
|Time|Topic|
|0–5 min|FIFO, linear vs. circular queue, and false overflow|
|5–15 min|Front, rear, and array tracing|
|15–25 min|Original C code and insertion|
|25–35 min|Deletion and peek|
|35–40 min|Display|
|40–45 min|Dry run and knowledge check|
|45–50 min|Programming tasks and wrap-up|

> [!summary] Key takeaway The array does not rotate. Its elements do not need to move. **Front identifies the first valid element, rear identifies the last valid element, and both indices can wrap around the array.**