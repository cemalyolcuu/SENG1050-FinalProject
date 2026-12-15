# SENG1050 - Final Group Project

**Course:** SENG1050 - Data Structures  
**Group Members:** Cemal Yolcu and Ridwan Oseni Abiodun

## Project Description

This is a courier inventory management program written in C.

The program reads parcel information from a text file and stores the parcels using a hash table and Binary Search Trees (BST).

Each parcel has a destination country, weight, and valuation.

## How to Run

1. Open the CourierProject solution in Visual Studio.
2. Make sure `couriers.txt` is in the same folder as `project.c`.
3. Build the project.
4. Run the program using Ctrl + F5.
5. Choose an option from the menu.

## Menu Options

1. Display all parcels for a country.
2. Display parcels lighter and heavier than a given weight.
3. Display total parcel weight and valuation for a country.
4. Display the cheapest and most expensive parcels.
5. Display the lightest and heaviest parcels.
6. Exit the program.

## Project Files

- `project.c` - Main C source code.
- `couriers.txt` - Sample parcel data.
- `checklist.md` - Project requirements checklist.

## Notes

The hash table has 127 buckets and uses the djb2 hash function.

The BST stores parcels based on their weight.

The program releases allocated memory before exiting.