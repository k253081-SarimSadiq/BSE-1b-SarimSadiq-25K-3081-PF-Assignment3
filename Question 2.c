#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {

    if (fuel <= 0 || planet > totalPlanets) {
        if (fuel <= 0)
            printf("Fuel exhausted. Spacecraft cannot continue the journey.\n");
        else
            printf("Journey completed successfully!\n");
        return;
    }

    fuel -= consumption;
    if (fuel < 0) fuel = 0;
    fuel += recharge;

    if (planet % 4 == 0) {
        fuel += solarBonus;
    }

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}


int main() {
    int fuel, consumption, recharge, solarBonus, totalPlanets;

    printf("Enter initial fuel: ");
    scanf("%d", &fuel);

    printf("Enter consumption per planet: ");
    scanf("%d", &consumption);

    printf("Enter recharge amount (gravitational assist): ");
    scanf("%d", &recharge);

    printf("Enter solar bonus after every 4th planet: ");
    scanf("%d", &solarBonus);

    printf("Enter total number of planets: ");
    scanf("%d", &totalPlanets);

    printf("\n--- Spacecraft Fuel Simulation ---\n");
    calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);

    return 0;
}

