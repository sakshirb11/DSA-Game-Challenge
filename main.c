#include <stdio.h>
#include <string.h>

#define MAX 20

// Customer structure
struct Customer
{
    int id;
    char name[30];
};

// Queue
struct Customer queue[MAX];

int front = 0, rear = -1;
int count = 0;
int nextID = 1;

int score = 0;
int ticketsSold = 0;
int lives = 3;

// Question bank using an array
char questions[3][100] = {
    "Which data structure follows FIFO?",
    "Which data structure follows LIFO?",
    "Which data structure is used in BFS?"
};

char options[3][50] = {
    "1.Stack  2.Queue  3.Tree",
    "1.Queue  2.Stack  3.Graph",
    "1.Stack  2.Queue  3.Array"
};

int answers[3] = {2, 2, 2};

// Display customers
void displayCustomers()
{
    if (count == 0)
    {
        printf("\nQueue is empty!\n");
        return;
    }

    printf("\n--- Customer Queue ---\n");

    for (int i = 0; i < count; i++)
    {
        int index = (front + i) % MAX;

        printf("ID: %d | Name: %s\n",
               queue[index].id,
               queue[index].name);
    }
}

// Add customer
void addCustomer()
{
    if (count == MAX)
    {
        printf("\nQueue is full!\n");
        return;
    }

    rear = (rear + 1) % MAX;

    queue[rear].id = nextID++;

    printf("\nEnter customer name: ");
    scanf("%29s", queue[rear].name);

    count++;

    printf("Customer added successfully!\n");
}

// Serve customer
void serveCustomer()
{
    if (count == 0)
    {
        printf("\nNo customers waiting!\n");
        return;
    }

    printf("\nCustomer: %s\n", queue[front].name);

    int q = ticketsSold % 3;

    printf("\nDSA Question: %s\n", questions[q]);
    printf("%s\n", options[q]);

    int choice;

    printf("Enter your answer (1-3): ");
    scanf("%d", &choice);

    if (choice == answers[q])
    {
        printf("\nCorrect answer! Ticket sold.\n");

        score += 10;
        ticketsSold++;

        front = (front + 1) % MAX;
        count--;
    }
    else
    {
        printf("\nWrong answer! Try again.\n");

        lives--;

        if (lives == 0)
        {
            printf("\nGAME OVER!\n");
        }
        else
        {
            printf("Remaining lives: %d\n", lives);
        }
    }
}

// Update customer
void updateCustomer()
{
    if (count == 0)
    {
        printf("\nQueue is empty!\n");
        return;
    }

    int id, found = 0;

    printf("\nEnter customer ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        int index = (front + i) % MAX;

        if (queue[index].id == id)
        {
            printf("Enter new name: ");
            scanf("%29s", queue[index].name);

            printf("Customer updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Customer not found!\n");
    }
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n===== TICKET COUNTER =====\n");
        printf("1. Add Customer\n");
        printf("2. Display Customers\n");
        printf("3. Serve Customer\n");
        printf("4. Update Customer\n");
        printf("5. Display Score\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addCustomer();
                break;

            case 2:
                displayCustomers();
                break;

            case 3:
                serveCustomer();
                break;

            case 4:
                updateCustomer();
                break;

            case 5:
                printf("\nTickets Sold: %d\n", ticketsSold);
                printf("Score: %d\n", score);
                printf("Lives Remaining: %d\n", lives);
                break;

            case 6:
                printf("\nThank you for playing!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}