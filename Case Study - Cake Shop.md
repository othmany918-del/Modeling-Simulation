# **Case Study: The Cake Shop Problem**

**Simulation & Modeling Analysis**

## **1. Problem Definition**

The proprietor of a cake shop faces a classic inventory management problem. He produces 10-inch white birthday cakes daily. The daily demand for these cakes is uncertain and fluctuates (stochastic).

* **The Dilemma:** The cakes are perishable.  
  * If he bakes too many, the leftovers must be sold at a salvage (scrap) value, which is lower than the cost, leading to a loss.  
  * If he bakes too few, he misses out on potential sales (lost profit), which is considered an opportunity cost.  
* **Objective:** To determine the optimal number of cakes to produce each day ($X$) in order to maximize the total expected profit ($Z$) over time.

## **2. Assumptions**

Based on the provided data and the "Newspaper Seller" methodology, we assume the following parameters:

### **Variables**

* $P$ **(Selling Price):** $8.50 per unit  
* $C$ **(Production Cost):** $5.00 per unit  
* $S$ **(Scrap/Salvage Value):** $2.50 per unit (for day-old cakes)  
* $X$**:** Number of cakes produced (Decision Variable)  
* $d$**:** Daily Demand (Random Variable)  
* $Z$**:** Daily Profit

### **Constraints & Conditions**

1. **Independent Demand:** The demand for one day does not affect the demand for the next.  
2. **No Carryover:** Cakes not sold on the day they are baked are sold as scrap immediately; they are not sold as fresh cakes the next day.  
3. **Lost Sales Penalty:** If demand exceeds supply ($d > X$), the shop incurs a "Lost Profit" cost equal to the profit margin per unit for every unsatisfied customer.

## **3\. Model Formulation**

The mathematical model for the daily profit $Z$ is divided into two conditional cases based on the relationship between Production ($X$) and Demand ($d$).

### **Case 1: Surplus ($X > d$)**

The shop produced more than required.

* **Revenue:** Derived only from the cakes sold ($P \times d$).  
* **Cost:** Incurred for all cakes produced ($C \times X$).  
* **Scrap:** Revenue from surplus cakes ($S \times (X - d)$).

$$Z = P(d) - C(X) + S(X - d)$$

Substituting the values ($P=8.5, C=5, S=2.5$):

$$Z = 8.5d - 5X + 2.5(X - d)$$
$$Z = 8.5d - 5X + 2.5X - 2.5d$$

Simplified Formula:

$$Z = 6d - 2.5X$$

### **Case 2: Shortage ($X \le d$)**

The shop produced fewer cakes than customers wanted.

* **Revenue:** Derived from selling all produced cakes ($P \times X$).  
* **Cost:** Incurred for all cakes produced ($C \times X$).  
* **Lost Profit:** The profit margin ($P-C$) multiplied by the missed sales ($d-X$).

$$Z = (P \times X) - (C \times X) - (d - X)(P - C)$$

Substituting the values ($P=8.5, C=5$):

$$Z = 8.5X - 5X - (d - X)(3.5)$$
$$Z = 3.5X - (3.5d - 3.5X)$$
$$Z = 3.5X - 3.5d + 3.5X$$

Simplified Formula:

$$Z = 7X - 3.5d$$

## **4. Flowchart**

The following logic describes the simulation algorithm implemented in the C++ code:

graph TD  
    A\[Start\] \--\> B\[Initialize P=8.5, C=5, S=2.5\]  
    B \--\> C\[Define Demand Probability Distribution CDF\]  
    C \--\> D\[Select Quantity X to Test e.g., 40\]  
    D \--\> E\[Start Simulation Loop Day 1 to N\]  
    E \--\> F\[Generate Random Number R 0-1\]  
    F \--\> G\[Determine Demand d from CDF\]  
    G \--\> H{Is X \> d?}  
    H \-- Yes Surplus \--\> I\[Calculate Z = 6d \- 2.5X\]  
    H \-- No Shortage \--\> J\[Calculate Z = 7X \- 3.5d\]  
    I \--\> K\[Add Z to Total Profit\]  
    J \--\> K  
    K \--\> L{Last Day?}  
    L \-- No \--\> E  
    L \-- Yes \--\> M\[Record Total Profit for X\]  
    M \--\> N{Are there more X quantities to test?}  
    N \-- Yes \--\> D  
    N \-- No \--\> O\[Compare Profits and Find Max Z\]  
    O \--\> P\[Print Best Quantity X\]  
    P \--\> Q\[End\]

## **5. Statistical Analysis & Simulation Method**

### **Methodology: Monte Carlo Simulation**

This study uses the Monte Carlo method to solve the probabilistic inventory problem. Since demand ($d$) is random, we cannot calculate a single deterministic profit. Instead, we:

1. **Sample:** Generate random numbers (0 to 1\) to simulate the stochastic behavior of customers based on a Cumulative Distribution Function (CDF).  
2. **Iterate:** Run the scenario over many fictitious days (e.g., 20 days) for each decision option ($X$).  
3. **Aggregate:** Sum the results to approximate the "Expected Value" of the profit.

### **Analysis of Results (Example)**

* **Risk vs. Reward:** \* Low Production ($X=40$): Low risk of unsold goods, but high "Lost Profit" opportunity cost.  
  * High Production ($X=100$): High risk of scrap (loss), but zero lost profit.  
* **Optimization:** The simulation sweeps through values of $X$ (40, 50, ..., 100). The value of $X$ that yields the highest cumulative $Z$ is identified as the optimal production level.

### **Validation**

To ensure accuracy, the simulation should be run for a sufficient number of days (Large $N$) to smooth out the variance caused by the random number generator. In this case study, $N=20$ days is used as a representative sample, similar to the lab guidelines.

### **Report should contain:**
1. [ ✓ ] Name of the case study
2. [ ✓ ] Team members (Name - Class, ID)
3. [ ✓ ] Problem definition
4. [ ✓ ] Assumptions
5. [ ✓ ] Model Formulation
6. [ ✓ ] Flow-chart
7. [  ] Code
8. [  ] Screenshot of the Output
9. [ ✓ ] Statistical Analysis