# Smart Campus Parking & Permit Management System (SCPPMS)

A C++ console-based software prototype implementing a Smart Campus Parking & Permit Management System using **Object-Oriented Programming (OOP)**, **MVC Architecture**, **SOLID Principles**, and **SQLite** persistence.

## Features
- **User & Vehicle Management:** Supports Students, Staff Members, and Visitors with vehicle registration.
- **Permit & Pass Processing:** Issuing, renewing, validating, and expiring parking permits and visitor passes.
- **Real-time Space & Zone Tracking:** Manages parking zones, capacity, and individual space availability.
- **Gate Entry & QR Code Integration:** Generates QR codes for authorizations using the `qrcodegen` library.
- **Enforcement & Payments:** Handles violations, fines, appeals, and payment processing.
- **Data Persistence:** Uses SQLite (`database/schema.sql`) for structured local storage.

## Architecture (MVC Pattern)
The project follows the **Model-View-Controller (MVC)** design pattern:
- **`models/`:** Core business entities (`User`, `Student`, `StaffMember`, `Visitor`, `Vehicle`, `ParkingAuthorization`, `Permit`, `VisitorPass`, `ParkingZone`, `ParkingSpace`, `GateEntry`, `Violation`, `Fine`, `Appeal`, `Payment`).
- **`views/`:** Console user interface (`ConsoleView`).
- **`controllers/`:** Business logic and external integrations (`DatabaseManager`, `PaymentGateway`, `ParkingSensorSystem`, `SecurityOfficer`, `UniversityIdentitySystem`).
- **`libs/`:** Third-party libraries (`sqlite3` and `qrcodegen`).
- **`tests/`:** Unit tests using `doctest`.

## SOLID Design Principles Applied
- **Single Responsibility Principle (SRP):** Each class has one clear responsibility (e.g., `DatabaseManager` handles persistence, `QRCodeGenerator` handles QR generation, `ConsoleView` handles UI output).
- **Open/Closed Principle (OCP):** Base classes like `User` and `ParkingAuthorization` can be extended (`Student`, `StaffMember`, `Permit`, `VisitorPass`) without modifying existing base logic.
- **Liskov Substitution Principle (LSP):** Derived classes (`Permit`, `VisitorPass`) can be used seamlessly through base class pointers (`std::shared_ptr<ParkingAuthorization>`).
- **Interface Segregation Principle (ISP):** Controllers and models expose focused, minimal public methods tailored to specific workflows.
- **Dependency Inversion Principle (DIP):** High-level modules interact with abstractions (`ParkingAuthorization`, `User`) rather than tightly coupling to concrete subclasses.

## Build & Run Instructions (CMake)
```bash
cmake -B build
cmake --build build
./build/SCPPMS
```

## Project Structure
```text
SCPPMS/
├── .github/workflows/       # GitHub Actions CI build pipeline
├── controllers/             # Business logic & system controllers
├── database/                # SQLite schema
├── docs/                    # Module documentation
├── generated/qr_codes/      # Generated QR code SVG outputs
├── libs/
│   ├── qrcode/              # Project Nayuki QR Code generator (MIT License)
│   └── sqlite/              # SQLite3 amalgamation
├── models/                  # Core domain entities (OOP hierarchy)
├── tests/                   # Automated unit tests (doctest)
├── views/                   # Console UI
├── CMakeLists.txt           # CMake build configuration
└── main.cpp                 # Application entry point
```
## Class Diagram
![UML Class Diagram](docs/UML.drawio.png)

## Automated Testing
Unit tests are located in `tests/test_enforcement.cpp` using the `doctest` framework.

## Third-Party Libraries
- **SQLite3** (Public Domain)
- **QR Code Generator library (C++)** by Project Nayuki (MIT License)
