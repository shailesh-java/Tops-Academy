# Kick & Bat Turf — Software Engineering M3-A1

**Live website:** Add your GitHub Pages URL here after publishing.

A simple box-cricket turf website and C booking management program for Kick & Bat Turf, Bopal, Ahmedabad.

## Project structure

```text
kick-and-bat-turf/
├── index.html
├── css/
│   └── style.css
├── program/
│   ├── turf.c
│   └── bookings.txt
├── planning/
│   ├── kanban-board.png
│   ├── kanban-board.drawio
│   ├── booking-flowchart.png
│   └── booking-flowchart.drawio
├── README.md
└── .gitignore
```

## Business rules

- Turf operates from 12:00 PM to 12:00 AM.
- Slots 1–6 cost Rs. 800 per hour.
- Slots 7–12 cost Rs. 1,200 per hour.
- Saturday and Sunday add Rs. 200 per hour.
- Bookings can be 1–3 consecutive hours and cannot go past midnight.
- A 3-hour booking receives a 10% discount.
- Cancellation keeps 20% as a fee and refunds 80%.
- Booking IDs start at 101.

## Run the C program

Open a terminal in the `program` folder.

### Windows (MinGW GCC)

```powershell
gcc -Wall -Wextra -std=c11 turf.c -o turf.exe
.\turf.exe
```

### Linux / macOS

```bash
gcc -Wall -Wextra -std=c11 turf.c -o turf
./turf
```

The program reads `bookings.txt` when it starts and saves all booking records when you choose **6. Save & Exit**. Keep the terminal's current folder as `program/` so the text file is found.

To begin the trainer's test sequence with an empty week, close the program and delete the contents of `program/bookings.txt` (or delete the file). The program will create it again on Save & Exit.

## Website

Open `index.html` in a browser. The page uses Bootstrap 5 from its CDN and includes responsive rate cards, all 12 slot timings, and a booking-request form with HTML validation attributes.

## GitHub Pages

1. Create a **public** GitHub repository named `kick-and-bat-turf`.
2. Upload the contents of this folder to the repository root.
3. Open **Settings → Pages**.
4. Under Build and deployment, choose **Deploy from a branch**.
5. Select branch `main` and folder `/ (root)`, then Save.
6. Wait for deployment and copy the published URL into the Live website line at the top of this README.

## Planning

The `planning/` folder contains the Kanban board and new-booking flowchart as PNG exports, plus editable Draw.io files.

## Important before assessment

Run the supplied test cases T1–T10 from the assessment PDF in order. The test data is dependent: T6 depends on T3, T7 cancels T2, and T10 checks persistence and the next booking ID. The website form is a request form only; it does not make a live reservation.
