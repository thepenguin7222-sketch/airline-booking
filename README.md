# Airline Booking System

C++ 期末專題 — 航班訂票系統

## 功能
- 類別繼承：`Ticket` → `EconomyTicket` / `BusinessTicket`
- STL：`vector`, `map`, `set`, `unique_ptr`
- 讀寫檔：訂單自動儲存至 `bookings.txt`
- 終端機 UI：互動式選單系統

## 編譯與執行
```bash
make
./airline
```

## 分支說明
| Branch | 內容 |
|--------|------|
| `feat/classes` | Ticket, EconomyTicket, BusinessTicket, Flight |
| `feat/booking` | Passenger, BookingSystem |
| `feat/fileio` | saveToFile / loadFromFile |
| `feat/ui` | main.cpp 終端機選單 |

## 專案結構
```
airline-booking/
├── Makefile
├── README.md
├── bookings.txt      (執行後自動產生)
└── src/
    ├── Ticket.h / .cpp
    ├── EconomyTicket.h / .cpp
    ├── BusinessTicket.h / .cpp
    ├── Flight.h / .cpp
    ├── Passenger.h / .cpp
    ├── BookingSystem.h / .cpp
    └── main.cpp
```
