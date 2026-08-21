// FlyingVehicle.cpp
// Cloud City Flying Vehicle System
// Version 0.2.0

#include <iostream>
#include <vector>
#include <cmath>
#include <thread>
#include <chrono>
#include <iomanip>

using namespace std;

// ================================
// CONSOLE COLORS
// ================================

const string RESET = "\033[0m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string RED = "\033[31m";
const string BLUE = "\033[34m";
const string CYAN = "\033[36m";
const string WHITE = "\033[37m";

// ================================
// FLYING VEHICLE CLASS
// ================================

class FlyingVehicle
{
private:
    string name;

    // 3D position
    double x;
    double y;
    double z;

    // Velocity
    double speed;

    // Maximum speed
    double maxSpeed;

    // Acceleration
    double acceleration;

public:
    FlyingVehicle(
        string n,
        double startX,
        double startY,
        double startZ,
        double startSpeed,
        double maximumSpeed)
        : name(n),
          x(startX),
          y(startY),
          z(startZ),
          speed(startSpeed),
          maxSpeed(maximumSpeed),
          acceleration(0)
    {
    }

    // ================================
    // GETTERS
    // ================================

    string getName() const
    {
        return name;
    }

    double getX() const
    {
        return x;
    }

    double getY() const
    {
        return y;
    }

    double getZ() const
    {
        return z;
    }

    double getSpeed() const
    {
        return speed;
    }

    // ================================
    // DISTANCE BETWEEN VEHICLES
    // ================================

    double distanceFrom(const FlyingVehicle &other) const
    {
        double dx = x - other.x;
        double dy = y - other.y;
        double dz = z - other.z;

        return sqrt(
            dx * dx +
            dy * dy +
            dz * dz);
    }

    // ================================
    // CHANGE SPEED
    // ================================

    void accelerate(double amount)
    {
        speed += amount;

        if (speed > maxSpeed)
            speed = maxSpeed;

        if (speed < 0)
            speed = 0;

        acceleration = amount;
    }

    // ================================
    // MOVE VEHICLE
    // ================================

    void move(double directionX,
              double directionY,
              double directionZ,
              double timeStep)
    {
        x += directionX * speed * timeStep;
        y += directionY * speed * timeStep;
        z += directionZ * speed * timeStep;
    }

    // ================================
    // DISPLAY VEHICLE
    // ================================

    void display() const
    {
        cout << BLUE
             << name
             << RESET

             << " | Position: ("
             << fixed
             << setprecision(1)
             << x << ", "
             << y << ", "
             << z << ")"

             << " | Speed: "
             << speed

             << " m/s"
             << endl;
    }
};

// =====================================
// MAIN
// =====================================

int main()
{
    // ---------------------------------
    // CREATE VEHICLES
    // ---------------------------------

    FlyingVehicle vehicleA(
        "Vehicle A",
        0, 0, 100,
        30, 100);

    FlyingVehicle vehicleB(
        "Vehicle B",
        1000, 0, 100,
        30, 100);

    // ---------------------------------
    // SIMULATION SETTINGS
    // ---------------------------------

    double timeStep = 0.1;

    int simulationSteps = 300;

    cout << CYAN;
    cout << "========================================\n";
    cout << "       CLOUD CITY VEHICLE SYSTEM\n";
    cout << "              VERSION 0.2.0\n";
    cout << "========================================\n";
    cout << RESET;

    cout << "\nStarting simulation...\n";

    this_thread::sleep_for(
        chrono::seconds(2));

    // =================================
    // SIMULATION LOOP
    // =================================

    for (int step = 0;
         step < simulationSteps;
         step++)
    {

        // -----------------------------
        // Clear terminal
        // -----------------------------

        cout << "\033[2J\033[H";

        // -----------------------------
        // Calculate distance
        // -----------------------------

        double distance =
            vehicleA.distanceFrom(vehicleB);

        // -----------------------------
        // Determine traffic state
        // -----------------------------

        string status;
        string statusColor;

        if (distance > 600)
        {
            status = "SAFE";
            statusColor = GREEN;

            // Increase speed
            vehicleA.accelerate(0.5);
            vehicleB.accelerate(0.5);
        }

        else if (distance > 350)
        {
            status = "APPROACHING";
            statusColor = YELLOW;

            // Small slowdown
            vehicleA.accelerate(-0.3);
            vehicleB.accelerate(-0.3);
        }

        else if (distance > 150)
        {
            status = "CAUTION";
            statusColor = YELLOW;

            // Stronger slowdown
            vehicleA.accelerate(-0.8);
            vehicleB.accelerate(-0.8);
        }

        else
        {
            status = "DANGER";
            statusColor = RED;

            // Emergency slowdown
            vehicleA.accelerate(-1.5);
            vehicleB.accelerate(-1.5);
        }

        // =================================
        // HEADER
        // =================================

        cout << CYAN;

        cout << "========================================\n";
        cout << "       CLOUD CITY TRAFFIC CONTROL\n";
        cout << "========================================\n";

        cout << RESET;

        // =================================
        // SIMULATION INFORMATION
        // =================================

        cout << "\n";

        cout << "Simulation time: "
             << fixed
             << setprecision(1)
             << step * timeStep
             << " seconds\n";

        cout << "Distance between vehicles: "
             << distance
             << " meters\n";

        cout << "Traffic status: "
             << statusColor
             << status
             << RESET
             << "\n";

        // =================================
        // VEHICLES
        // =================================

        cout << "\n";

        vehicleA.display();
        vehicleB.display();

        // =================================
        // VISUAL REPRESENTATION
        // =================================

        cout << "\n";

        cout << GREEN
             << "A"
             << RESET;

        int visualDistance =
            static_cast<int>(
                distance / 25);

        if (visualDistance > 60)
            visualDistance = 60;

        cout << string(
            visualDistance,
            '-');

        if (distance < 150)
        {
            cout << RED;
        }
        else if (distance < 350)
        {
            cout << YELLOW;
        }
        else
        {
            cout << GREEN;
        }

        cout << "B"
             << RESET;

        // =================================
        // SPEED INDICATOR
        // =================================

        cout << "\n\n";

        cout << "A speed: "
             << vehicleA.getSpeed()
             << " m/s";

        cout << "       ";

        cout << "B speed: "
             << vehicleB.getSpeed()
             << " m/s";

        // =================================
        // MOVE VEHICLES
        // =================================

        vehicleA.move(
            1, 0, 0,
            timeStep);

        vehicleB.move(
            -1, 0, 0,
            timeStep);

        // =================================
        // WAIT
        // =================================

        this_thread::sleep_for(
            chrono::milliseconds(100));
    }

    cout << "\n\n";
    cout << CYAN
         << "Simulation complete."
         << RESET
         << endl;

    return 0;
}
