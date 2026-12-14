
#include <stdio.h>
#include <string.h>

struct Message {
    int id;
    char sender[50];
    char receiver[50];
    char content[200];
};

void saveMessages(struct Message messages[], int count) {
    FILE *fp = fopen("messages.dat", "wb");

    if (fp == NULL) {
        printf("Error saving messages!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(messages, sizeof(struct Message), count, fp);

    fclose(fp);
}

int loadMessages(struct Message messages[]) {
    FILE *fp = fopen("messages.dat", "rb");
    int count = 0;

    if (fp == NULL) {
        return 0;
    }

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > 100) {
        fclose(fp);
        return 0;
    }

    if (fread(messages, sizeof(struct Message), count, fp) != count) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return count;
}

int main() {
    struct Message messages[100];
    int choice, count, i;

    count = loadMessages(messages);

    do {
        printf("\n===== SECRET MESSAGE VAULT =====\n");
        printf("1. Add New Message\n");
        printf("2. View All Messages\n");
        printf("3. Search Message\n");
        printf("4. Update Message\n");
        printf("5. Delete Message\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                if (count >= 100) {
                    printf("Vault is full!\n");
                    break;
                }

                printf("Enter Message ID: ");
                scanf("%d", &messages[count].id);
                getchar();

                printf("Enter Sender: ");
                fgets(messages[count].sender, 50, stdin);
                messages[count].sender[strcspn(messages[count].sender, "\n")] = '\0';

                printf("Enter Receiver: ");
                fgets(messages[count].receiver, 50, stdin);
                messages[count].receiver[strcspn(messages[count].receiver, "\n")] = '\0';

                printf("Enter Message: ");
                fgets(messages[count].content, 200, stdin);
                messages[count].content[strcspn(messages[count].content, "\n")] = '\0';

                count++;

                saveMessages(messages, count);

                printf("Message added successfully!\n");
                break;

            case 2:
                if (count == 0) {
                    printf("No messages found!\n");
                } else {
                    printf("\n===== ALL MESSAGES =====\n");

                    for (i = 0; i < count; i++) {
                        printf("\nMessage ID: %d\n", messages[i].id);
                        printf("Sender: %s\n", messages[i].sender);
                        printf("Receiver: %s\n", messages[i].receiver);
                        printf("Message: %s\n", messages[i].content);
                    }
                }
                break;

            case 3: {
                int searchID, found = 0;

                printf("Enter Message ID to search: ");
                scanf("%d", &searchID);

                for (i = 0; i < count; i++) {
                    if (messages[i].id == searchID) {
                        printf("\nMessage Found!\n");
                        printf("Message ID: %d\n", messages[i].id);
                        printf("Sender: %s\n", messages[i].sender);
                        printf("Receiver: %s\n", messages[i].receiver);
                        printf("Message: %s\n", messages[i].content);

                        found = 1;
                        break;
                    }
                }

                if (found == 0) {
                    printf("Message not found!\n");
                }
                break;
            }

            case 4: {
                int updateID, found = 0;

                printf("Enter Message ID to update: ");
                scanf("%d", &updateID);

                for (i = 0; i < count; i++) {
                    if (messages[i].id == updateID) {
                        getchar();

                        printf("Enter New Sender: ");
                        fgets(messages[i].sender, 50, stdin);
                        messages[i].sender[strcspn(messages[i].sender, "\n")] = '\0';

                        printf("Enter New Receiver: ");
                        fgets(messages[i].receiver, 50, stdin);
                        messages[i].receiver[strcspn(messages[i].receiver, "\n")] = '\0';

                        printf("Enter New Message: ");
                        fgets(messages[i].content, 200, stdin);
                        messages[i].content[strcspn(messages[i].content, "\n")] = '\0';

                        saveMessages(messages, count);

                        printf("Message updated successfully!\n");
                        found = 1;
                        break;
                    }
                }

                if (found == 0) {
                    printf("Message not found!\n");
                }
                break;
            }

            case 5: {
                int deleteID, found = 0;

                printf("Enter Message ID to delete: ");
                scanf("%d", &deleteID);

                for (i = 0; i < count; i++) {
                    if (messages[i].id == deleteID) {

                        for (int j = i; j < count - 1; j++) {
                            messages[j] = messages[j + 1];
                        }

                        count--;

                        saveMessages(messages, count);

                        printf("Message deleted successfully!\n");
                        found = 1;
                        break;
                    }
                }

                if (found == 0) {
                    printf("Message not found!\n");
                }
                break;
            }

            case 6:
                printf("Exiting Secret Message Vault. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}
