# Automated Vehicle Prescription System

A C++ console program that recommends cars based on your budget, fuel type, car category, usage, transmission and seating needs.

## Features

- **Car prescription:** answer six questions and get up to five recommended cars, each with a match score out of 10
- **Browse:** view cars by category (Hatchback, Sedan, SUV, MUV) or all at once
- **Compare:** see two cars side by side, including comfort and efficiency scores. Add the fuel type to pick a version, such as `Nexon Electric`
- **Statistics:** price and mileage figures, and car counts by category and fuel type

The built-in database has 28 cars. Prices are in lakhs of rupees.

## How to run

You need a C++ compiler that supports C++17, such as g++.

```bash
g++ -std=c++17 -o VehiclePrescription main.cpp
```

```bash
./VehiclePrescription
```

On Windows, run `VehiclePrescription.exe` instead.

Capital letters do not matter when you type an option, so `petrol` and `Petrol` both work. The program writes its car list to `car_data.txt` each time it starts.

## How scoring works

Cars outside your budget are left out. The rest earn points:

| Check | Points |
|---|---|
| Within budget | 30 |
| Fuel type matches | 20 |
| Category matches | 20 |
| Usage matches | 15 |
| Transmission matches | 10 |
| Enough seats | 5 |
| Comfort score | up to 5 |
| Efficiency score | up to 5 |

Efficiency is based on mileage. Electric cars use no fuel, so they get the full efficiency score.

The total, out of 110, is scaled to a match score out of 10. Apart from budget, your answers are preferences rather than strict filters, so a car that misses one can still appear lower in the list.

## C++ concepts used

- Abstract base class, inheritance and polymorphism (`Car` and its four derived classes)
- Function and operator overloading
- Templates
- Custom exceptions
- File handling

## Team

Batch 25BT03

| Name | Contribution |
|---|---|
| Neerav Katoch | System flow design and decision-making logic |
| Agastya Singh Rawat | Core C++ functionality, conditional statements, functions and data handling |
| Arnav Singh | User interface, testing and output clarity |
