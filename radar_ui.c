#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// Configuration
#define COM_PORT "\\\\.\\COM3" // CHANGE THIS to your Arduino's COM Port (e.g., COM3, COM5)
#define MAX_DISTANCE 40

void printUI(int angle, int distance) {
    system("cls"); // Clear terminal
    printf("\n======================================================\n");
    printf("              REAL-TIME RADAR DASHBOARD               \n");
    printf("======================================================\n\n");
    
    printf("  [+] Scanning Angle : %03d Degrees\n", angle);
    printf("  [+] Object Distance: %02d cm\n\n", distance);
    
    printf("  Proximity Visualizer (Max 40cm):\n  ");
    printf("[");
    
    // Draw ASCII Bar based on distance
    for(int i = 0; i < MAX_DISTANCE; i++) {
        if(i < distance) {
            printf("=");
        } else if (i == distance && distance < MAX_DISTANCE) {
            printf(">");
        } else {
            printf(" ");
        }
    }
    printf("]\n\n");
    
    if (distance < 10) {
        printf("  [!] WARNING: Object extremely close!\n");
    } else {
        printf("  [-] Status: Safe distance.\n");
    }
    printf("\n======================================================\n");
    printf("Press Ctrl+C to exit...\n");
}

int main() {
    HANDLE hSerial;
    DCB dcbSerialParams = {0};

    // Open Serial Port
    hSerial = CreateFile(COM_PORT, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hSerial == INVALID_HANDLE_VALUE) {
        printf("Error: Could not open %s. Please check your Arduino port.\n", COM_PORT);
        return 1;
    }

    // Set Serial Parameters (9600 Baud)
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    GetCommState(hSerial, &dcbSerialParams);
    dcbSerialParams.BaudRate = CBR_9600;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    SetCommState(hSerial, &dcbSerialParams);

    char buffer[256];
    int bufIdx = 0;
    DWORD bytesRead;

    printf("Starting Radar UI...\n");

    // Infinite loop reading from Arduino
    while (1) {
        char c;
        if (ReadFile(hSerial, &c, 1, &bytesRead, NULL) && bytesRead > 0) {
            if (c == '.') { // End of data packet sent by Arduino
                buffer[bufIdx] = '\0';
                int angle = 0, distance = 0;
                
                // Parse the comma separated values
                if (sscanf(buffer, "%d,%d", &angle, &distance) == 2) {
                    printUI(angle, distance);
                }
                bufIdx = 0; // Reset buffer
            } else {
                if (bufIdx < 255) buffer[bufIdx++] = c;
            }
        }
    }

    CloseHandle(hSerial);
    return 0;
}