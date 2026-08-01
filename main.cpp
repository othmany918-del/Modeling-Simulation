#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// Generate random number between low and high
double RandReal(double low, double high) {
    double r = (double)rand() / (double)RAND_MAX; 
    return low + r * (high - low);
}

int main() {
    // Problem Configuration
    double sellingPrice = 8.5;
    double unitCost = 5.0;
    double salvageValue = 2.5;
    double lostProfitPerUnit = sellingPrice - unitCost; 

    // Demand Distribution
    int dailyDemandValues[7] = {40, 50, 60, 70, 80, 90, 100};
    double cumulativeDemandProb[7] = {0.10, 0.30, 0.60, 0.80, 0.90, 0.95, 1.00};

    int simulationDays = 20;
    double maxTotalProfit = 0;
    int optimalCakes = 0;

    // Make sure to generate random numbers each execution
    srand((unsigned)time(0));

    cout<<"--------------------------------------------------------"<<endl;
    cout<<"       Cake Shop Simulation (Case Study)"<<endl;
    cout<<"--------------------------------------------------------"<<endl;
    cout<<"Params: P (Selling Price) = $"<<sellingPrice<<", C (Unit Cost) = $"<<unitCost<<", S (Scrap Price) = $"<<salvageValue<<endl;
    cout<<"Lost Profit Margin: $"<<lostProfitPerUnit<<endl;
    cout<<"--------------------------------------------------------"<<endl;

    // Simulation Logic
    for(int i = 0; i < 7; i++) {
        int producedCakes = dailyDemandValues[i];
        double totalProfit = 0;

        for(int day = 1; day <= simulationDays; day++) {
            double randomNum = RandReal(0, 1);

            int dailyDemand = 0;
            for(int k = 0; k < 7; k++) {
                if (randomNum <= cumulativeDemandProb[k]) {
                    dailyDemand = dailyDemandValues[k];
                    break;
                }
            }

            double dailyProfit = 0;

            if (producedCakes > dailyDemand) {
                // Surplus
                double revenue = sellingPrice * dailyDemand;
                double productionCost = unitCost * producedCakes;
                double scrapRevenue = salvageValue * (producedCakes - dailyDemand);
                dailyProfit = revenue - productionCost + scrapRevenue;
            } else {
                // Shortage
                double revenue = sellingPrice * producedCakes;
                double productionCost = unitCost * producedCakes;
                double lostProfit = (dailyDemand - producedCakes) * lostProfitPerUnit;
                dailyProfit = revenue - productionCost - lostProfit;
            }

            totalProfit += dailyProfit;
        }

        cout<<"Quantity X = "<<left<<setw(3)<<producedCakes<<" | Total Profit ("<<simulationDays<<" days) = $"<<fixed<<setprecision(2)<<totalProfit<<endl;

        if (totalProfit > maxTotalProfit) {
            maxTotalProfit = totalProfit;
            optimalCakes = producedCakes;
        }
    }

    // Final Conclusion
    cout<<"--------------------------------------------------------"<<endl;
    cout<<"OPTIMAL DECISION:"<<endl;
    cout<<"The Best Production Quantity is X = "<<optimalCakes<<endl;
    cout<<"Maximum Total Profit achieved = $"<<maxTotalProfit<<endl;
    cout<<"--------------------------------------------------------"<<endl;

    return 0;
}