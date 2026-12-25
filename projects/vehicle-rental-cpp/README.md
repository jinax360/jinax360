# Vehicle rental in C++

A console application for managing a rental desk. It tracks available vehicles, optional services, advance payments and final bills during one session.

## Build and run

From this directory, use a C++17 compiler.

```sh
g++ -std=c++17 -Wall -Wextra BasicRental.cpp -o rental
./rental
```

Enter the starting stock for each of the 11 vehicle types. Choose 1 to check availability, 2 to book, 3 to hand over the vehicle and 4 to record its return. Option 5 retrieves a completed bill.

## Try a cancellation

Start with one of each vehicle. Book one vehicle and check availability. Choose 6, enter the rental ID and confirm. The vehicle should be back in stock. Try cancelling the same record again to verify that stock cannot increase twice.

The program keeps records in memory. Exiting clears them. Refunds and charges are calculations only.
