#include <stdio.h>
#include <string.h>
#include <time.h>

struct Donor {
    char name[50];
    char bloodGroup[5];
    char city[50];
    char phone[15];
    int day, month, year;
};

struct Donor donors[100];
int count = 0;

int daysBetween(int d, int m, int y) {
    struct tm date = {0};

    date.tm_mday = d;
    date.tm_mon = m - 1;
    date.tm_year = y - 1900;

    time_t t1 = mktime(&date);
    time_t t2 = time(NULL);

    return (int)(difftime(t2, t1) / 86400);
}

void addDonor() {
    if (count >= 100) {
        printf("Donor list is full!\n");
        return;
    }

    printf("\nEnter Donor Name: ");
    scanf(" %49[^\n]", donors[count].name);

    printf("Enter Blood Group: ");
    scanf("%4s", donors[count].bloodGroup);

    printf("Enter City: ");
    scanf(" %49[^\n]", donors[count].city);

    printf("Enter Phone Number: ");
    scanf("%14s", donors[count].phone);

    printf("Enter Last Donation Date (DD MM YYYY): ");
    scanf("%d %d %d", &donors[count].day,
          &donors[count].month, &donors[count].year);

    count++;

    printf("\nDonor Added Successfully!\n");
}

void searchBlood() {
    char blood[5];
    int found = 0;

    printf("\nEnter Blood Group: ");
    scanf("%4s", blood);

    for (int i = 0; i < count; i++) {
        if (strcmp(donors[i].bloodGroup, blood) == 0) {
            printf("\nName: %s | City: %s | Phone: %s\n",
                   donors[i].name, donors[i].city,
                   donors[i].phone);
            found = 1;
        }
    }

    if (!found)
        printf("No donors found!\n");
}

void searchCity() {
    char city[50];
    int found = 0;

    printf("\nEnter City: ");
    scanf(" %49[^\n]", city);

    for (int i = 0; i < count; i++) {
        if (strcasecmp(donors[i].city, city) == 0) {
            printf("\nName: %s | Blood Group: %s | Phone: %s\n",
                   donors[i].name, donors[i].bloodGroup,
                   donors[i].phone);
            found = 1;
        }
    }

    if (!found)
        printf("No donors found!\n");
}

void compatibleGroups() {
    char blood[5];

    printf("\nEnter Patient Blood Group: ");
    scanf("%4s", blood);

    printf("\nCompatible Donor Blood Groups:\n");

    if (strcmp(blood, "O-") == 0)
        printf("O-\n");
    else if (strcmp(blood, "O+") == 0)
        printf("O-, O+\n");
    else if (strcmp(blood, "A-") == 0)
        printf("O-, A-\n");
    else if (strcmp(blood, "A+") == 0)
        printf("O-, O+, A-, A+\n");
    else if (strcmp(blood, "B-") == 0)
        printf("O-, B-\n");
    else if (strcmp(blood, "B+") == 0)
        printf("O-, O+, B-, B+\n");
    else if (strcmp(blood, "AB-") == 0)
        printf("O-, A-, B-, AB-\n");
    else if (strcmp(blood, "AB+") == 0)
        printf("All blood groups\n");
    else
        printf("Invalid Blood Group!\n");
}

void checkEligibility() {
    printf("\nDonor Eligibility:\n");

    for (int i = 0; i < count; i++) {
        int days = daysBetween(donors[i].day,
                               donors[i].month,
                               donors[i].year);

        printf("\nName: %s\n", donors[i].name);

        if (days >= 90)
            printf("Status: Eligible to donate\n");
        else if (days >= 0)
            printf("Status: Not Eligible (Wait %d more days)\n",
                   90 - days);
        else
            printf("Status: Invalid future donation date\n");
    }
}

int main() {
    int choice;

    do {
        printf("\n===== BLOOD DONOR MANAGEMENT SYSTEM =====\n");
        printf("1. Add Donor\n");
        printf("2. Search by Blood Group\n");
        printf("3. Search by City\n");
        printf("4. Compatible Blood Groups\n");
        printf("5. Check Donor Eligibility\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addDonor(); break;
            case 2: searchBlood(); break;
            case 3: searchCity(); break;
            case 4: compatibleGroups(); break;
            case 5: checkEligibility(); break;
            case 6: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");break;
        }
    } while (choice != 6);
    return 0;
}





