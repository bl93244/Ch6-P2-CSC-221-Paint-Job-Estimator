// Ch6 P2 CSC 221 Paint Job Estimator.cpp : This file contains the 'main' function. Program execution begins and ends there.
/*
Program File Name: "Ch6 P1 CSC 221 Paint Job Estimator"
Programmer: Brendan Livingstone
Date: May 2026
Requirements: Write a program that allows the user to enter data for a paint job and recieve an estimate

Planning (X for completed):
X    >Ask for price per gallon, # rooms, and square feet of each room
X        >Make sure to clear square feet vector each loop
X    >Create a calculating function that takes those data values and outputs the rest of the information as a vector
X        >Data to calculate: Total Gallons, Total Paint Cost, Total Labor Hours, Total Labor Price, Total Price
X        >Make sure to clear vector each loop
X    >Create a display function that takes the calculated information and outputs it for the user
X    >Ask user if it would like to go again
*/

#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <iomanip>

std::vector<double> calc(std::vector<double> sqf, double paintprice, int rooms) {
    
    std::vector<double> values;
    double sqftotal;

    sqftotal = std::accumulate(sqf.begin(), sqf.end(), 0);
    //gallons [0]
    values.push_back(sqftotal/110);
    //paint total [1]
    values.push_back(values[0] * paintprice);
    //labor [2]
    values.push_back(8 * (sqftotal/110));
    //laborprice [3]
    values.push_back(25 * values[2]);
    //total [4]
    values.push_back(values[3] + values[1]);
    
    return values;

    values.clear();
}

void display(double gallons, double labor, double paintprice, double painttotal, double laborprice, double total) {
    std::cout << std::fixed << std::setprecision(2) << "\nYour information for the paint job: \n" << "  Total gallons of paint: " << gallons << " gallons\n";
    std::cout << std::fixed << std::setprecision(2) << "  Cost per gallon of paint: $" << paintprice << "\n" << "  Total cost of paint: $" << painttotal << "\n";
    std::cout << std::fixed << std::setprecision(2) << "  Hours of labor required: " << labor << " hours\n" << "  Cost of the Labor: $" << laborprice << "\n" << "  Total cost: $" << total << "\n";
}


int main()
{
    int rooms, cont, roomcheck, paintcheck, sqfcheck;
    double sqf, paintprice;
    std::vector<double> roomsqf, values;

    do {
        //get data

        do {
            std::cout << "\nHow many rooms are you going to paint?";
            std::cin >> rooms;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            if (rooms >= 1) {
                roomcheck = 1;
            }
            else {
                std::cout << "\nPlease enter a room number greater than 0.";
                roomcheck = 0;
            }
        } while (roomcheck == 0);

        for (int i = 0; i < rooms; i++) {
            do {
                std::cout << "\nHow many square feet are in room " << i+1 << "?";
                std::cin >> sqf;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                if (sqf > 0) {
                    sqfcheck = 1;
                }
                else {
                    std::cout << "\nPlease enter a square footage greater than 0.";
                    sqfcheck = 0;
                }
            } while (sqfcheck == 0);
            roomsqf.push_back(sqf);
        }

        do {
            std::cout << "\nWhat is the price per gallon of paint?";
            std::cin >> paintprice;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            if (paintprice >= 10) {
                paintcheck = 1;
            }
            else {
                std::cout << "\nPlease enter a paint price greater than $10 per gallon.";
                paintcheck = 0;
            }
        } while (paintcheck == 0);

        //calculate and display
        values = calc(roomsqf, paintprice, rooms);

        display(values[0], values[2], paintprice, values[1], values[3], values[4]);

        values.clear();
        roomsqf.clear();

        std::cout << "Would you like to go again?(Enter 1 for yes and 0 for no.)";
        std::cin >> cont;
        std::cin.clear();
        std::cin.ignore(1000, '\n');

    } while (cont == 1);
}