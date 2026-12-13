#include <iostream>
#include "airport.h"
#include "bst.h"

using namespace std;

void addFlightSynced(listAirline &L, nodeAdr &root, string airlineCode,
                     string codeDest, string destiny, int hours, int minutes, int capacity) {
    airline* parent = findAirline(&L, airlineCode);
    if (parent == nullptr) {
        cout << "Airline " << airlineCode << " not found." << endl;
        return;
    }
    int totalMins = convertTimeToMinutes(hours, minutes);
    if (totalMins == -1) {
        cout << "Invalid time! Hours must be 0-23 and minutes 0-59." << endl;
        return;
    }

    bool clashFound = false;
    checkClash(root, totalMins, codeDest, airlineCode, destiny, clashFound);

    airplane* newPlane = CreateNewAirplane(codeDest, destiny, totalMins, capacity);
    insertChildAirline(L, parent, newPlane);

    node* newNode = createNewNode(totalMins, codeDest, airlineCode, destiny, capacity);
    insertNode(root, newNode);

    cout << "Flight " << codeDest << " added to " << airlineCode << " at ";
    displayTimeInHoursAndMinutes(totalMins);
    cout << "." << endl;
}

void loadSampleData(listAirline &L, nodeAdr &root) {
    if (findAirline(&L, "GA") == nullptr) {
        insertLastAirline(L, CreateNewAirline("GA", "Garuda Indonesia", "Indonesia"));
    }
    if (findAirline(&L, "JT") == nullptr) {
        insertLastAirline(L, CreateNewAirline("JT", "Lion Air", "Indonesia"));
    }
    if (findAirline(&L, "QG") == nullptr) {
        insertLastAirline(L, CreateNewAirline("QG", "Citilink", "Indonesia"));
    }

    addFlightSynced(L, root, "GA", "GA-402", "Bali", 8, 30, 180);
    addFlightSynced(L, root, "GA", "GA-204", "Yogyakarta", 7, 0, 150);
    addFlightSynced(L, root, "GA", "GA-310", "Surabaya", 10, 0, 160);

    addFlightSynced(L, root, "JT", "JT-610", "Jakarta", 8, 30, 189);
    addFlightSynced(L, root, "JT", "JT-101", "Surabaya", 8, 45, 180);
    addFlightSynced(L, root, "JT", "JT-720", "Makassar", 12, 15, 189);

    addFlightSynced(L, root, "QG", "QG-800", "Medan", 6, 30, 180);
    addFlightSynced(L, root, "QG", "QG-912", "Balikpapan", 14, 20, 180);

    cout << "Sample dataset loaded (3 airlines, 8 flights)." << endl;
}

int main() {
    listAirline L;
    nodeAdr root;
    createListAirline(L);
    createBST(root);

    int choice;

    do {
        cout << "\n=== AIRPORT FLIGHT SCHEDULE SYSTEM ===" << endl;
        cout << "1.  Load Sample Dataset" << endl;
        cout << "2.  Add Airline" << endl;
        cout << "3.  Add Flight" << endl;
        cout << "4.  Search Airline" << endl;
        cout << "5.  Search Flight" << endl;
        cout << "6.  Delete Flight" << endl;
        cout << "7.  Delete Airline" << endl;
        cout << "8.  Display All Airlines & Flights (MLL)" << endl;
        cout << "9.  Display Flight Schedule (BST)" << endl;
        cout << "10. BST Diagnostics & Metrics" << endl;
        cout << "0.  Exit" << endl;
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                loadSampleData(L, root);
                break;

            case 2: {
                int insertType;
                string code, name, country, prevCode;
                cout << "1. Insert First\n2. Insert Last\n3. Insert After\nChoose: ";
                cin >> insertType;
                cout << "Airline Code: ";
                cin >> code;
                if (findAirline(&L, code) != nullptr) {
                    cout << "Airline already exists." << endl;
                    break;
                }
                cout << "Airline Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Country: ";
                getline(cin, country);

                airline* newAir = CreateNewAirline(code, name, country);
                switch (insertType) {
                    case 1:
                        insertFirstAirline(L, newAir);
                        break;
                    case 2:
                        insertLastAirline(L, newAir);
                        break;
                    case 3:
                        cout << "Insert after Airline Code: ";
                        cin >> prevCode;
                        if (findAirline(&L, prevCode) == nullptr) {
                            cout << "Previous airline not found." << endl;
                            delete newAir;
                        } else {
                            insertAfterAirline(L, findAirline(&L, prevCode), newAir);
                        }
                        break;
                    default:
                        cout << "Invalid choice." << endl;
                        delete newAir;
                        break;
                }
                break;
            }

            case 3: {
                string airlineCode, codeDest, destiny;
                int hours, minutes, capacity;
                cout << "Airline Code: ";
                cin >> airlineCode;
                cout << "Flight Code (e.g. GA-402): ";
                cin >> codeDest;
                cout << "Destination City: ";
                cin.ignore();
                getline(cin, destiny);
                cout << "Departure Hour (0-23): ";
                cin >> hours;
                cout << "Departure Minute (0-59): ";
                cin >> minutes;
                cout << "Capacity: ";
                cin >> capacity;
                addFlightSynced(L, root, airlineCode, codeDest, destiny, hours, minutes, capacity);
                break;
            }

            case 4: {
                string code;
                cout << "Airline Code: ";
                cin >> code;
                airline* found = findAirline(&L, code);
                if (found != nullptr) {
                    cout << "Found: " << found->code << " - " << found->name
                         << " (" << found->country << ")" << endl;
                } else {
                    cout << "Airline not found." << endl;
                }
                break;
            }

            case 5: {
                int searchType;
                cout << "1. Search in MLL\n2. Search in BST\nChoose: ";
                cin >> searchType;
                switch (searchType) {
                    case 1: {
                        string airCode, flightCode;
                        cout << "Airline Code: ";
                        cin >> airCode;
                        airline* parent = findAirline(&L, airCode);
                        if (parent == nullptr) {
                            cout << "Airline not found." << endl;
                            break;
                        }
                        cout << "Flight Code: ";
                        cin >> flightCode;
                        airplane* plane = findAirplane(parent, flightCode);
                        if (plane != nullptr) {
                            cout << "Found: " << plane->codeDestination << " -> " << plane->destiny
                                 << " at ";
                            displayTimeInHoursAndMinutes(plane->time);
                            cout << " (Capacity: " << plane->capacity << ")" << endl;
                        } else {
                            cout << "Flight not found." << endl;
                        }
                        break;
                    }
                    case 2: {
                        int h, m;
                        cout << "Hour (0-23): ";
                        cin >> h;
                        cout << "Minute (0-59): ";
                        cin >> m;
                        int mins = convertTimeToMinutes(h, m);
                        if (mins == -1) {
                            cout << "Invalid time." << endl;
                            break;
                        }
                        node* res = findNode(root, mins);
                        if (res != nullptr) {
                            cout << "Found: " << res->codeDestination << " (" << res->codeAirline
                                 << " -> " << res->destiny << ") at ";
                            displayTimeInHoursAndMinutes(res->keyHoursMinutes);
                            cout << endl;
                        } else {
                            cout << "No flight found at that time." << endl;
                        }
                        break;
                    }
                    default:
                        cout << "Invalid choice." << endl;
                        break;
                }
                break;
            }

            case 6: {
                string airCode, flightCode;
                cout << "Airline Code: ";
                cin >> airCode;
                airline* parent = findAirline(&L, airCode);
                if (parent == nullptr) {
                    cout << "Airline not found." << endl;
                    break;
                }
                cout << "Flight Code to delete: ";
                cin >> flightCode;
                airplane* target = findAirplane(parent, flightCode);
                if (target == nullptr) {
                    cout << "Flight not found." << endl;
                    break;
                }
                int flightTime = target->time;
                // Identify the flight by time, airline and flight code.
                if (!deleteNode(root, flightTime, airCode, flightCode)) {
                    cout << "Flight not found in BST. Deletion canceled." << endl;
                    break;
                }
                deleteAirplane(parent, flightCode);
                cout << "Flight " << flightCode << " deleted." << endl;
                break;
            }

            case 7: {
                string airCode;
                cout << "Airline Code to delete: ";
                cin >> airCode;
                airline* target = findAirline(&L, airCode);
                if (target == nullptr) {
                    cout << "Airline not found." << endl;
                    break;
                }
                airplane* currPlane = target->firstPlane;
                while (currPlane != nullptr) {
                    deleteNode(root, currPlane->time, airCode, currPlane->codeDestination);
                    currPlane = currPlane->next;
                }
                deleteAirline(L, airCode);
                cout << "Airline " << airCode << " and its flights deleted." << endl;
                break;
            }

            case 8:
                cout << "\nTotal Airlines: " << countAirline(&L) << endl;
                displayAirline(&L);
                break;

            case 9: {
                int dispType;
                cout << "1. In-Order\n2. Pre-Order\n3. Post-Order\n4. Tree View\nChoose: ";
                cin >> dispType;
                if (root == nullptr) {
                    cout << "Schedule is empty." << endl;
                    break;
                }
                switch (dispType) {
                    case 1:
                        displayInOrder(root);
                        break;
                    case 2:
                        displayPreOrder(root);
                        break;
                    case 3:
                        displayPostOrder(root);
                        break;
                    case 4:
                        displayTree(root, 0);
                        break;
                    default:
                        cout << "Invalid choice." << endl;
                        break;
                }
                break;
            }

            case 10: {
                cout << "Total Flights: " << countNodes(root) << endl;
                cout << "BST Height: " << height(root) << endl;
                node* minNode = findMinNode(root);
                node* maxNode = findMaxNode(root);
                if (minNode != nullptr) {
                    cout << "Earliest: " << minNode->codeDestination << " at ";
                    displayTimeInHoursAndMinutes(minNode->keyHoursMinutes);
                    cout << endl;
                }
                if (maxNode != nullptr) {
                    cout << "Latest: " << maxNode->codeDestination << " at ";
                    displayTimeInHoursAndMinutes(maxNode->keyHoursMinutes);
                    cout << endl;
                }
                break;
            }

            case 0:
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid option." << endl;
                break;
        }
    } while (choice != 0);

    return 0;
}