#include <iostream>
#include <string>
#include <vector>

#include "controllers/include/DatabaseManager.h"
#include "controllers/include/ParkingSensorSystem.h"
#include "controllers/include/SecurityOfficer.h"
#include "views/include/ConsoleView.h"

using namespace std;

int main() {

    DatabaseManager database;

    if (!database.connect()) {
        cerr << "Failed to connect to database." << endl;
        return 1;
    }

    if (!database.initializeSchema()) {
        cerr << "Failed to initialize database schema." << endl;
        database.disconnect();
        return 1;
    }

    ParkingSensorSystem sensor(&database);

    if (!sensor.initialize()) {
        cerr << "Failed to initialize parking sensor system." << endl;
        database.disconnect();
        return 1;
    }

    ConsoleView view;

    SecurityOfficer officer(
        "STF-SEC-001",
        "Security Officer",
        "security@university.edu",
        "password",
        "2026-01-01"
    );

    officer.loadFromFiles("database");
    officer.updateOverdueFines();

    view.displayHeader();

    bool running = true;

    while (running) {

        view.displayMainMenu();

        int choice = view.promptMenuChoice();

        switch (choice) {

        case 1:
            sensor.runSyncCycle();
            view.displayZonesAndSpaces(sensor.getCachedZones());
            break;

        case 2: {
            string plate = view.promptString("Enter vehicle plate number: ");
            string gate = view.promptString("Enter gate name: ");

            sensor.processVehicleEntry(plate, gate);
            view.displayBarrierStatus(sensor.isBarrierOpen());
            break;
        }

        case 3: {
            string plate = view.promptString("Enter vehicle plate number: ");
            string space = view.promptString("Enter parking space ID: ");

            sensor.processVehicleExit(plate, space);
            view.displayBarrierStatus(sensor.isBarrierOpen());
            break;
        }

        case 4: {
            string space = view.promptString("Enter parking space ID: ");
            int status = view.promptInt(
                "Enter 1 if occupied, 0 if available: "
            );

            if (status == 0 || status == 1) {
                sensor.updateSensorReading(space, status == 1);
                view.displayMessage("Sensor update submitted.");
            } else {
                view.displayError("Invalid sensor status.");
            }
            break;
        }

        case 5:
            sensor.runSyncCycle();
            view.displayMessage("Sensor synchronization completed.");
            break;

        case 6:
            view.displayGateLogs(database.getRecentGateEntries());
            break;

        case 7: {
            string plate = view.promptString("Enter vehicle plate number: ");
            string type = view.promptString("Enter violation type: ");
            string location = view.promptString("Enter violation location: ");
            string photo = view.promptString("Enter photo path (or leave empty): ");

            string violationId = officer.recordViolationByPlate(
                plate, type, location, photo
            );

            view.displayMessage(officer.getLastMessage());

            if (!violationId.empty()) {
                const Fine* fine = officer.getFineForViolation(violationId);

                if (fine != nullptr) {
                    cout << "Fine ID: " << fine->getId() << endl;
                    cout << "Fine Amount: "
                         << Fine::moneyText(fine->getAmount())
                         << " EGP" << endl;
                    cout << "Fine Status: "
                         << fine->getStatus() << endl;
                }

                officer.saveToFiles("database");
            }
            break;
        }

        case 8: {
            string ownerId = view.promptString("Enter owner ID: ");

            vector<Fine> fines = officer.getFinesForOwner(ownerId);

            if (fines.empty()) {
                view.displayMessage("No fines found for this owner.");
            } else {
                for (const auto& fine : fines) {
                    fine.display();
                }
            }
            break;
        }

        case 9: {
            string fineId = view.promptString("Enter fine ID: ");
            string card = view.promptString("Enter 16-digit card number: ");

            if (officer.payFine(fineId, card)) {
                officer.saveToFiles("database");
            }

            view.displayMessage(officer.getLastMessage());
            break;
        }

        case 10: {
            string fineId = view.promptString("Enter fine ID: ");
            string reason = view.promptString("Enter appeal reason: ");

            string appealId = officer.submitAppeal(fineId, reason);

            if (!appealId.empty()) {
                officer.saveToFiles("database");
            }

            view.displayMessage(officer.getLastMessage());
            break;
        }

        case 11: {
            vector<Appeal> appeals = officer.getAppealsUnderReview();

            if (appeals.empty()) {
                view.displayMessage("No appeals under review.");
            } else {
                for (const auto& appeal : appeals) {
                    appeal.display();
                }
            }
            break;
        }

        case 12: {
            string appealId = view.promptString("Enter appeal ID: ");

            int decision = view.promptInt(
                "Enter 1 to accept or 0 to reject: "
            );

            if (decision == 0 || decision == 1) {
                if (officer.reviewAppeal(appealId, decision == 1)) {
                    officer.saveToFiles("database");
                }

                view.displayMessage(officer.getLastMessage());
            } else {
                view.displayError("Invalid decision.");
            }
            break;
        }

        case 0:
            running = false;
            officer.saveToFiles("database");
            view.displayMessage("Thank you for using SCPPMS.");
            break;

        default:
            view.displayError("Invalid menu choice. Try again.");
        }
    }

    database.disconnect();

    return 0;
}
