#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define MAX_FRAMES 10
#define WINDOW_SIZE 4

void sendFrames(int start, int windowSize, int totalFrames);
int receiveAcknowledgment(int start, int windowSize, int totalFrames);

int main() {
    int totalFrames, windowSize;
    printf("Enter the total number of frames to send: ");
    scanf("%d", &totalFrames);
    printf("Enter the window size: ");
    scanf("%d", &windowSize);
    if (windowSize > totalFrames) {
        printf("Window size should be less than or equal to total frames!\n");
        return 1;
    }
    int base = 0;
    while (base < totalFrames) {
        sendFrames(base, windowSize, totalFrames);
        base = receiveAcknowledgment(base, windowSize, totalFrames);
    }
    printf("\nAll frames successfully transmitted!\n");
    return 0;
}

void sendFrames(int start, int windowSize, int totalFrames) {
    printf("\nSending frames: ");
    for (int i = start; i < start + windowSize && i < totalFrames; i++) {
        printf("%d ", i);
        sleep(1);
    }
    printf("\n");
}

int receiveAcknowledgment(int start, int windowSize, int totalFrames) {
    int ack;
    int loss = rand() % 2;
    if (loss) {
        ack = start + (rand() % (windowSize - 1) + 1);
        printf("\nACK received up to frame %d. Retransmitting from frame %d\n", ack, ack);
    } else {
        ack = start + windowSize;
        if (ack > totalFrames) {
            ack = totalFrames;
        }
        printf("\nACK received for all frames up to %d.\n", ack);
    }
    return ack;
}
