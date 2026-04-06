# 🏧 ATM System — C++ Console App

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue?style=flat-square&logo=cplusplus)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey?style=flat-square&logo=windows)
![File I/O](https://img.shields.io/badge/Storage-File%20I%2FO-orange?style=flat-square)
![Auth](https://img.shields.io/badge/Auth-Account%20%2B%20PinCode-red?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-yellow?style=flat-square)

A console-based **ATM Simulation System** written in C++ that puts the experience in the hands of the **client**. Authenticate with your account number and PIN, then perform real banking operations — quick withdraw, normal withdraw, deposit, and balance check — all persisted to a shared `Clients.txt` file.

> 🔗 **Related — Bank Management System v3 (Admin Side):** [Bank-Client-Management-v3](https://github.com/bashichda/-Bank-Client-Management-System-C-Console-App)

---

## 📸 Preview

```
----------------------------------------------
                Login Screen
----------------------------------------------
Enter Account Number : A1001
Enter PinCode        : 1234

===========================================
                ATM Main Menue Screen
===========================================
        [1] Quick Withdraw.
        [2] Normal Withdraw.
        [3] Deposit.
        [4] Check Balance.
        [5] Logout.
===========================================

===========================================
                Quick Withdraw
===========================================
        [1] 20          [2] 50
        [3] 100         [4] 200
        [5] 400         [6] 600
        [7] 800         [8] 1000
        [9] Exit
===========================================
Your Balance is 15000
```

---

## ✨ Features

- 🔐 **Secure Login** — authenticate with Account Number + PinCode
- ⚡ **Quick Withdraw** — 8 preset amounts (20, 50, 100, 200, 400, 600, 800, 1000)
- 💵 **Normal Withdraw** — enter any custom amount (must be a multiple of 5)
- 💰 **Deposit** — add any positive amount to your account
- 📊 **Check Balance** — view your current account balance instantly
- 🔒 **Overdraft Protection** — blocks any withdrawal that exceeds available balance
- 💾 **Real-time persistence** — every transaction is saved immediately to `Clients.txt`
- 🔁 **Logout & re-login** — switch accounts without restarting the app
- ✅ **Input validation** — invalid amounts and out-of-range options are rejected

---

## 🗂️ Project Structure

```
ATM-System/
│
├── main.cpp         # Full ATM source code
├── Clients.txt      # Shared clients data file (used by Bank Management System)
└── README.md        # Project documentation
```

> ⚠️ This system reads from the same `Clients.txt` used by the **Bank Management System**. Both can run side by side on the same data.

---

## 🧱 Code Architecture

### Data Structures

| Component | Type | Description |
|---|---|---|
| `sClient` | `struct` | Account number, pin, name, phone, balance, delete flag |
| `CurrentClient` | `global sClient` | Stores the authenticated client's session |
| `enATMMainMenueOptions` | `enum` | ATM menu choices: QuickWithdraw, NormalWithdraw, Deposit, CheckBalance, Logout |

### ATM Flow

```
Login Screen
    └── Authenticate (AccountNumber + PinCode) from Clients.txt
            └── ATM Main Menu
                ├── [1] Quick Withdraw ──► Choose preset amount (20–1000)
                │                          Check balance → Confirm → Save
                ├── [2] Normal Withdraw ─► Enter amount (multiple of 5)
                │                          Check balance → Confirm → Save
                ├── [3] Deposit ─────────► Enter positive amount → Confirm → Save
                ├── [4] Check Balance ───► Display current balance
                └── [5] Logout ──────────► Back to Login Screen
```

### Key Functions

| Function | Description |
|---|---|
| `Login()` | Login loop — retries until valid account + PIN entered |
| `FindClientByAccountNumberAndPinCode()` | Searches `Clients.txt` for matching credentials |
| `LoadClientInfo()` | Sets `CurrentClient` global on successful login |
| `ShowQuickWithdrawScreen()` | Displays preset amounts and handles selection |
| `GetQuickWithdrawAmount()` | Maps option (1–8) to a withdraw amount |
| `PerformQuickWithdrawOptions()` | Validates balance then calls deposit with negative amount |
| `ShowNormalWithdrawScreen()` | Reads custom amount (multiple of 5) and processes withdrawal |
| `ReadWithdrawAmount()` | Validates that entered amount is a multiple of 5 |
| `ShowDepositScreen()` | Reads positive amount and credits the account |
| `ReadPositiveAmount()` | Validates that entered amount is greater than 0 |
| `ShowCheckBalanceScreen()` | Displays `CurrentClient.AccountBalance` |
| `DepositBalanceToClientByAccountNumber()` | Core transaction — updates balance in vector and saves to file |
| `LoadClientsDataFromFile()` | Reads all client records into `vector<sClient>` |
| `SaveDataClientsInFile()` | Writes updated client vector back to `Clients.txt` |
| `ConvertLineToRecord()` | Parses a `#//#` delimited line into an `sClient` struct |
| `ConvertRecordToLine()` | Serializes an `sClient` struct into a delimited string |

---

## 🚀 Getting Started

### Prerequisites

- A C++ compiler (e.g. **g++**, **MSVC**, **MinGW**)
- Windows OS *(uses `system("cls")` and `system("pause")` — Windows only)*
- A `Clients.txt` file with at least one client record

### Compile & Run

**Using g++ (MinGW / terminal):**
```bash
g++ main.cpp -o ATMSystem
./ATMSystem
```

**Using Visual Studio:**
1. Create a new **Empty C++ Project**
2. Add `main.cpp` to the project
3. Press `Ctrl + F5` to build and run

### First Run Setup

Create a `Clients.txt` file in the same folder as the executable:

```
A1001#//#1234#//#Mohammed El Amrani#//#0612345678#//#15000.000000
A1002#//#5678#//#Sara Benali#//#0698765432#//#8500.500000
```

Then log in with Account Number `A1001` and PinCode `1234`.

---

## 🎮 How to Use

1. Run the program — the **Login Screen** appears
2. Enter your **Account Number** and **PinCode**
3. On success, the **ATM Main Menu** appears
4. Choose an operation:

| Option | Action |
|---|---|
| `1` | Quick Withdraw — pick a preset amount |
| `2` | Normal Withdraw — type any amount (multiple of 5) |
| `3` | Deposit — add money to your account |
| `4` | Check Balance — see your current balance |
| `5` | Logout — return to login screen |

---

## 🧠 Transaction Logic

**Quick Withdraw:**
```
Select preset (20 / 50 / 100 / 200 / 400 / 600 / 800 / 1000)
→ Check: amount ≤ CurrentClient.AccountBalance
→ Confirm (y/n)
→ balance -= amount → Save to Clients.txt → Update session
```

**Normal Withdraw:**
```
Enter amount (must be multiple of 5)
→ Check: amount ≤ CurrentClient.AccountBalance
→ Confirm (y/n)
→ balance -= amount → Save to Clients.txt → Update session
```

**Deposit:**
```
Enter positive amount
→ Confirm (y/n)
→ balance += amount → Save to Clients.txt → Update session
```

---

## 💾 File Format

Shared with the Bank Management System — `Clients.txt` uses `#//#` as delimiter:

```
AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance
A1001#//#1234#//#Mohammed El Amrani#//#0612345678#//#15000.000000
```

---

## 🛠️ Technologies Used

- **Language:** C++
- **Libraries:** `<iostream>`, `<fstream>`, `<vector>`, `<string>`, `<iomanip>`
- **Concepts:** Structs, Enums, File I/O, Vectors, Session Management, Input Validation, Overdraft Protection

---

## 🔮 Possible Improvements

- [ ] Add a **PIN change** option from the ATM menu
- [ ] Implement **daily withdrawal limits**
- [ ] Add **transaction receipt** printout (saved to a log file)
- [ ] Show **mini statement** of last N transactions
- [ ] Add **card lock** after 3 failed login attempts
- [ ] Port to **cross-platform** (remove `system()` calls)

---

## 👨‍💻 Author

> Built with ❤️ as part of a C++ learning journey.

Feel free to fork, star ⭐, or contribute!

---

## 📄 License

This project is licensed under the **MIT License** — free to use and modify.
