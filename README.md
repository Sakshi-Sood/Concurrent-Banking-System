# C++ Banking System

A modular banking system implemented in C++. The project simulates core banking operations such as account management, transactions, and fund transfers while maintaining thread safety and persistent storage.

The system is designed to be extensible and will continue to evolve as new features and architectural improvements are introduced.

---

## Architecture

The project follows a modular design separating core components such as account management, transaction handling, and data persistence. This structure allows individual modules to be extended or replaced without major changes to the overall system.

### Storage Layer
The current implementation uses a lightweight local file-based database for persistence. The storage layer is designed so it can be replaced with a relational or NoSQL database (e.g., SQLite, PostgreSQL) in future versions.

### Concurrency Model
The system supports concurrent operations using C++ threading primitives. Critical operations are protected using `std::mutex` to prevent race conditions and maintain consistent account state during concurrent access.

### Transaction Validation
Invalid operations such as insufficient balance or incorrect transaction values are rejected before state changes occur.

### Extensibility
The object-oriented structure allows new features to be integrated easily, including:

- Additional account types (Checking, Savings, Credit)
- Background processing tasks (interest calculation, scheduled transactions)
- Alternative user interfaces (web or desktop applications)

---

## Current Features

### Account Management
- Create and manage accounts with unique identifiers.

### Transactions
- Deposit funds into accounts.
- Withdraw funds with validation checks to prevent invalid operations.

### Inter-Account Transfers
- Transfer funds safely between accounts.

### Persistent Storage
- Account data is stored locally and loaded when the application starts.

### Command-Line Interface
- Menu-driven CLI for interacting with the system.

---

## Technology Stack

**Language**
- C++ (C++11 or later)

**Standard Library Usage**
- `std::unordered_map` for account storage
- `std::vector` for dynamic collections
- `std::shared_ptr` for memory management

**Concurrency**
- `std::mutex`
- `std::lock_guard`

**File Handling**
- `std::ifstream`
- `std::ofstream`

---

## Project Structure

- `include/Account.h`: Class definition for individual bank accounts.
- `src/Account.cpp`: Implementation of core account operations (deposit, withdraw, data retrieval).
- `include/Bank.h`: Class definition for the central bank manager.
- `src/Bank.cpp`: Implementation of overarching bank logic including account mapping, transfers, and persistent disk I/O.
- `src/main.cpp`: Entry point containing the interactive command-line interface loop.
- `bank_database.txt`: Auto-generated flat file used for persistent local storage.

---

## Getting Started

### Prerequisites
A modern C++ compiler (e.g., GCC, Clang, or MSVC) supporting C++11 or later.

### Compilation
Navigate to the root directory of the project and compile all source files. For example, using `g++`:

```bash
g++ src/*.cpp -o bank_program
```

### Running the Application

**Windows:**
```powershell
.\bank_program.exe
```

**Linux / Mac:**
```bash
./bank_program
```

---

## Future Roadmap

The system is designed with a scalable foundation for ongoing development. Planned enhancements include:

- **Transaction History**: Generating logs for every deposit, withdrawal, and transfer to provide detailed account statements.
- **Authentication**: Implementing hashed PIN/password mechanisms for secure individual account access.
- **SQL Integration**: Upgrading the simple file format to a relational database (e.g., SQLite) for highly robust data querying.
- **Asynchronous Services**: Adding dedicated background threads for continuous parallel processing (e.g., automated loan reviews or interest calculations).
