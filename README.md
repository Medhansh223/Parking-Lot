# Parking Lot System (C++ LLD Implementation)

A clean, thread-safe, and header-only command-line implementation of a multi-floor **Parking Lot System** in C++.

This project is designed with modularity, extensibility, and clean Low-Level Design (LLD) principles.

---

## 🚀 Features

- **Header-Only Architecture**: Fully inline header (`.h`) design ensuring fast compilation and clean deployment.
- **Thread-Safe Operations**: Thread safety guaranteed via `std::mutex` and `std::atomic<bool>` concurrency guards, allowing safe multi-threaded entries and exits.
- **Dynamic Pricing Strategies**: Supports switching between peak-sensitive Time-Based and flat Event-Based hourly pricing models at runtime.
- **Multiple Payment Modes**: Integrated payment processing supports Cash, UPI, and Card transactions.
- **Decoupled Factories**: Extensible creational patterns used for constructing vehicles, pricing strategies, and payment handlers dynamically.

---

## 📂 Project Structure

```bash
├── main.cpp                # Program entrypoint (orchestrates simulation)
├── Makefile                # Standard compilation build script
├── enums
│   ├── GateType.h          # Enum representing gate type (ENTRY, EXIT)
│   ├── PaymentMode.h       # Enum representing payment mode (CASH, UPI, CARD)
│   ├── PaymentStatus.h     # Enum representing payment status (PENDING, SUCCESS, FAILED)
│   ├── PricingStrategyType.h # Enum representing pricing model type
│   └── VehicleType.h       # Enum representing vehicle type (CAR, BIKE, TRUCK)
├── factory
│   ├── PaymentStrategyFactory.h # Factory for instantiating payment methods
│   ├── PricingStrategyFactory.h # Factory for instantiating pricing strategy models
│   └── VehicleFactory.h    # Factory for instantiating concrete Vehicle types
├── model
│   ├── Bike.h              # Bike vehicle implementation
│   ├── Car.h               # Car vehicle implementation
│   ├── EntryGate.h         # Entry gate representing parking entry controller
│   ├── ExitGate.h          # Exit gate representing vehicle exit and payment handler
│   ├── Gate.h              # Base class representing a gate
│   ├── ParkingFloor.h      # Floor coordinating spots and availability
│   ├── ParkingSpot.h       # Individual parking spot managing occupancy atomically
│   ├── Ticket.h            # Builder pattern implementation of the parking ticket
│   ├── Truck.h             # Truck vehicle implementation
│   └── Vehicle.h           # Abstract base class representing a vehicle
├── service
│   ├── ParkingLot.h        # Main parking engine managing floors, tickets, and gates
│   └── PaymentProcessor.h  # Controller class coordinating payments
├── strategy
│   ├── payment
│   │   ├── CardPayment.h   # Card transaction payment strategy
│   │   ├── CashPayment.h   # Cash transaction payment strategy
│   │   ├── PaymentStrategy.h # Abstract interface class for payments
│   │   └── UpiPayment.h    # UPI transaction payment strategy
│   └── pricing
│       ├── EventBasedPricing.h # Flat rate hourly pricing strategy implementation
│       ├── PricingStrategy.h # Abstract interface class for fee calculations
│       └── TimeBasedPricing.h # Peak-sensitive hourly pricing strategy implementation
└── utils
    └── DateTimeParser.h    # Stream-based standard date-time string parser utility
```

---

## 🛠️ Compilation & Execution

Compile the source code using the provided `Makefile` on any C++17 compliant compiler:

```bash
# Compile the application
clang++ -std=c++17 main.cpp -o parking_lot

# Run the parking lot application
./parking_lot_app
```

## 📐 Design & Architecture

The low-level design utilizes the following patterns:

### 1. Strategy Pattern
Used to decouple and swap algorithms at runtime:
* **`PricingStrategy`**: Implemented by [TimeBasedPricing](file:///Users/medhansh/Desktop/parking_lot/strategy/pricing/TimeBasedPricing.h) (peak/non-peak calculation) and [EventBasedPricing](file:///Users/medhansh/Desktop/parking_lot/strategy/pricing/EventBasedPricing.h) (flat hourly rate).
* **`PaymentStrategy`**: Implemented by [CashPayment](file:///Users/medhansh/Desktop/parking_lot/strategy/payment/CashPayment.h), [UpiPayment](file:///Users/medhansh/Desktop/parking_lot/strategy/payment/UpiPayment.h), and [CardPayment](file:///Users/medhansh/Desktop/parking_lot/strategy/payment/CardPayment.h).

### 2. Factory Pattern
Encapsulates object creation logic:
* **`VehicleFactory`**: Instantiates concrete `Vehicle` subclasses (`Car`, `Bike`, `Truck`).
* **`PricingStrategyFactory`**: Instantiates different pricing strategies.
* **`PaymentStrategyFactory`**: Instantiates payment strategies based on `PaymentMode`.

### 3. Builder Pattern
* **`Ticket::Builder`**: A nested builder class inside `Ticket` to construct immutable `Ticket` objects step-by-step with clean method chaining.
