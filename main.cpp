#include <algorithm>
#include <iostream>
#include <string>

int main() {
    constexpr int maxBattery = 100;
    constexpr int chargeValue = 20;
    constexpr int targetDistance = 50;
    constexpr int ecoCost = 5;
    constexpr int driveCost = 10;
    constexpr int turboCost = 25;
    constexpr int mudExtraCost = 5;

    int battery = maxBattery;
    int remainingDistance = targetDistance;
    int driveCount = 0;
    int chargeCount = 0;
    int elapsedSeconds = 0;
    std::string command;

    const auto isChargingStation = [](int position) {
        return position == 15 ||
               position == 28 || position == 39;
    };

    const auto isMud = [](int position) {
        return position >= 20 && position < 35;
    };

    std::cout << "Commands: drive, eco, turbo, charge, quit" << std::endl;
    std::cout << "Charging stations: 15, 28, 39 m" << std::endl;
    std::cout << "Battery: " << battery << "%" << std::endl;
    std::cout << "Progress: 0 / " << targetDistance << " m" << std::endl;

    while (true) {
        const int position = targetDistance - remainingDistance;
        const int terrainExtra = isMud(position) ? mudExtraCost : 0;

        std::cout << std::endl;

        if (isChargingStation(position)) {
            std::cout << "Charging available. Type 'charge'." << std::endl;
        }

        std::cout << "eco:   1 m | costs " << ecoCost + terrainExtra
                  << "% battery" << std::endl;
        std::cout << "drive: 2 m | costs " << driveCost + terrainExtra
                  << "% battery" << std::endl;
        std::cout << "turbo: 4 m | costs " << turboCost + terrainExtra
                  << "% battery" << std::endl;
        std::cout << "Command: ";

        if (!(std::cin >> command) || command == "quit") {
            break;
        }

        if (command == "drive" || command == "eco" || command == "turbo") {
            int cost = driveCost;
            int stepDistance = 2;

            if (command == "eco") {
                cost = ecoCost;
                stepDistance = 1;
            } else if (command == "turbo") {
                cost = turboCost;
                stepDistance = 4;
            }

            cost += terrainExtra;

            if (terrainExtra > 0) {
                std::cout << "Terrain: \033[38;5;130mmud\033[0m" << std::endl;
            }

            if (battery < cost) {
                std::cout << "Not enough battery to drive" << std::endl;
            } else {
                battery -= cost;
                remainingDistance = std::max(0, remainingDistance - stepDistance);
                ++driveCount;
                ++elapsedSeconds;
            }
        } else if (command == "charge") {
            if (!isChargingStation(position)) {
                std::cout << "No charging station here" << std::endl;
                continue;
            }

            if (battery < maxBattery) {
                battery = std::min(maxBattery, battery + chargeValue);
                ++chargeCount;
                elapsedSeconds += 3;
            }

            if (battery == maxBattery) {
                std::cout << "Battery is full" << std::endl;
            }
        } else {
            std::cout << "Invalid command" << std::endl;
            continue;
        }

        const int currentPosition = targetDistance - remainingDistance;

        std::cout << std::endl;
        std::cout << "Battery: " << battery << "%" << std::endl;
        std::cout << "Progress: " << currentPosition
                  << " / " << targetDistance << " m" << std::endl;

        if (remainingDistance == 0) {
            std::cout << "Mission complete!" << std::endl;
            break;
        }

        const int minDriveCost =
            ecoCost + (isMud(currentPosition) ? mudExtraCost : 0);

        if (!isChargingStation(currentPosition) && battery < minDriveCost) {
            std::cout << "Mission failed: rover stranded" << std::endl;
            break;
        }

        int nextStation = 0;

        if (currentPosition < 15) {
            nextStation = 15;
        } else if (currentPosition < 28) {
            nextStation = 28;
        } else if (currentPosition < 39) {
            nextStation = 39;
        }

        if (nextStation > 0) {
            std::cout << "Next charging station: " << nextStation << " m ("
                      << nextStation - currentPosition << " m ahead)"
                      << std::endl;
        } else {
            std::cout << "No charging stations ahead" << std::endl;
        }

        if (battery > 0 && battery <= 20) {
            std::cout << "Battery is low" << std::endl;
        }
    }

    std::cout << "Mission time: " << elapsedSeconds << " s" << std::endl;
    std::cout << "Total drives: " << driveCount << std::endl;
    std::cout << "Total charges: " << chargeCount << std::endl;

    return 0;
}