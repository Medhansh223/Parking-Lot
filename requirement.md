# Parking Lot System Requirements

This document details the functional and design requirements of the Parking Lot System.

---

## 🏗️ Extensibility & Customization

### 1. What types of vehicles should our system support?
The system should be extensible to support different vehicle types such as **bikes, cars, trucks, buses**, etc.

### 2. Can a parking spot accommodate any vehicle type?
No, each parking spot supports a **specific vehicle type**.

### 3. How to calculate the prices for parking?
The system should support multiple pricing strategies, including:
* **Time-based** (with peak/non-peak pricing)
* **Event-based** (concerts, weekends, etc.)

### 4. Should the system support multiple payment methods?
Yes. The system must be extendable to accommodate various payment methods such as **UPI, Credit Card, Cash**, etc.

---

## ⚙️ Dynamic Configuration

### 1. How many floors and parking slots can the parking lot have?
The system should allow **dynamic configuration** of floors and slots per floor. Each slot must be mapped to a vehicle type.

### 2. How many gates should our system support?
The system should support **multiple entry and exit gates**:
* A ticket should be generated at entry, containing vehicle details, entry timestamp, etc.
* At exit, this ticket will be used to calculate the final cost.

---

## 🔒 Concurrency & Scale

### 1. Are we building a system for just one physical parking lot or do we want to scale it to multiple lots in the future?
Single parking lot.

### 2. Do we need to ensure that no two vehicles get the same parking spot?
**Yes.** The system must use proper locking mechanisms or synchronized access to ensure thread-safe parking slot assignment.
