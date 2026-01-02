Veterinary Clinic Management System

A console-based veterinary clinic management system developed in C++. Manages appointments, doctor records, and client information with their pets.

Features

- Doctor registration with specializations (General Medicine, Oncology, Physiotherapy, Wildlife)
- Client and pet registration (cats and dogs)
- Appointment scheduling system
- View appointments by doctor or client
- File-based data persistence

How to Run

Compilation

**Linux/macOS:**
```bash
g++ main.cpp -o vet_system
./vet_system
```

**Windows:**
```bash
g++ main.cpp -o vet_system.exe
vet_system.exe
```

Usage

The program displays a menu with the following options:
1. Register a doctor
2. Register a client and pet
3. Schedule an appointment
4. View appointments by doctor
5. View appointments by client
6. Exit

Data Storage

The system creates three text files to store data:
- `DOCTORES.txt` - Doctor records
- `CLIENTES.txt` - Client and pet information
- `CITAS.txt` - Appointment records

Requirements

- C++ compiler (g++, MinGW, MSVC, or Clang)
- C++11 or higher