#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Persistent calculation with cumulative win
int do_calculation()
{
    int spent, win, net;
    int total_win = 0;

    FILE *f_read = fopen("total_win.txt", "r");
    if (f_read)
    {
        fscanf(f_read, "%d", &total_win);
        fclose(f_read);
    }

    printf("Enter the amount customer spent: ");
    scanf("%d", &spent);
    printf("Enter the win money collected this time: ");
    scanf("%d", &win);

    total_win += win;
    net = spent - total_win;

    printf("Spent: %d, Total Win: %d, You give back: %d\n", spent, total_win, net);

    FILE *f_history = fopen("history.txt", "a");
    if (f_history)
    {
        fprintf(f_history, "Spent: %d, Total Win: %d, You give back: %d\n", spent, total_win, net);
        fprintf(f_history, "------------------\n");
        fclose(f_history);
    }

    FILE *f_write = fopen("total_win.txt", "w");
    if (f_write)
    {
        fprintf(f_write, "%d", total_win);
        fclose(f_write);
    }

    return net;
}

// Show calculation history with day numbers
void show_history()
{
    FILE *f = fopen("history.txt", "r");
    if (!f)
    {
        printf("No history found.\n");
        return;
    }

    char line[256];
    int day = 1;

    printf("\n---- Calculation History ----\n");

    while (fgets(line, sizeof(line), f))
    {
        if (strstr(line, "------------------"))
        {
            day++;
            continue;
        }
        printf("%d: %s", day, line);
    }

    printf("-----------------------------\n");
    fclose(f);
}

// Minimized ice cream calculation
void ft_ice_cream_calculation()
{
    char *flavors[] = {
        "Citrone", "Vanilla", "Nouga", "Mangue", "Pistache",
        "Startacilla", "Ananas", "Biscuit Italiano", "Azzuro Cielo",
        "Framboise", "Caramel", "Fraise", "Chocolat", "Cafe", "Cookies"};

    int quantities[15];
    FILE *f = fopen("icecream.txt", "a");
    if (!f)
    {
        printf("Error opening icecream file!\n");
        return;
    }

    for (int i = 0; i < 15; i++)
    {
        printf("Give how much you have in %s: ", flavors[i]);
        scanf("%d", &quantities[i]);
    }

    printf("\n---- Ice Cream Results ----\n");
    fprintf(f, "---- Ice Cream Results ----\n");

    for (int i = 0; i < 15; i++)
    {
        int remaining = quantities[i] - 180;
        printf("%s: %d remains\n", flavors[i], remaining);
        fprintf(f, "%s: %d remains\n", flavors[i], remaining);
    }

    printf("----------------------------\n");
    fprintf(f, "----------------------------\n\n");
    fclose(f);
}

// Show ice cream history with day numbers
void show_icecream_history()
{
    FILE *f = fopen("icecream.txt", "r");
    if (!f)
    {
        printf("No ice cream history found.\n");
        return;
    }

    char line[256];
    int day = 1;

    printf("\n==== Ice Cream History ====\n");

    while (fgets(line, sizeof(line), f))
    {
        if (strstr(line, "---- Ice Cream Results ----"))
        {
            printf("\nDay %d:\n", day);
            day++;
            continue;
        }
        if (strstr(line, "----------------------------"))
            continue;
        printf("%s", line);
    }

    printf("===========================\n");
    fclose(f);
}
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pause_screen()
{
    printf("\nPress Enter to continue...");
    while (getchar() != '\n')
        ;      // clear buffer
    getchar(); // wait for Enter
}

// ----- Main Program ----- //

int main()
{
    int running = 1;

    while (running)
    {
        clear_screen();
        int choice;
        printf("------------------------------------------------\n");
        printf("                 MAIN MENU\n");
        printf("------------------------------------------------\n");
        printf("1 - Calculation menu\n");
        printf("2 - Ice Cream menu\n");
        printf("0 - Quit\n");
        printf("------------------------------------------------\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
        {
            int sub;
            do
            {
                clear_screen();
                printf("------------------------------------------------\n");
                printf("             CALCULATION MENU\n");
                printf("------------------------------------------------\n");
                printf("1 - Do calculation\n");
                printf("2 - Show calculation history\n");
                printf("0 - Return to main menu\n");
                printf("------------------------------------------------\n");
                printf("Choice: ");
                scanf("%d", &sub);

                switch (sub)
                {
                case 1:
                    do_calculation();
                    pause_screen();
                    break;
                case 2:
                    show_history();
                    pause_screen();
                    break;
                case 0:
                    printf("Returning to main menu...\n");
                    break;
                default:
                    printf("Invalid choice\n");
                    pause_screen();
                }
            } while (sub != 0);
            break;
        }

        case 2:
        {
            int ice_cream;
            do
            {
                clear_screen();
                printf("------------------------------------------------\n");
                printf("              ICE CREAM MENU\n");
                printf("------------------------------------------------\n");
                printf("1 - Ice cream calculation (end of work)\n");
                printf("2 - Show ice cream history\n");
                printf("0 - Return to main menu\n");
                printf("------------------------------------------------\n");
                printf("Choice: ");
                scanf("%d", &ice_cream);

                switch (ice_cream)
                {
                case 1:
                    ft_ice_cream_calculation();
                    pause_screen();
                    break;
                case 2:
                    show_icecream_history();
                    pause_screen();
                    break;
                case 0:
                    printf("Returning to main menu...\n");
                    pause_screen();
                    break;
                default:
                    printf("Invalid choice\n");
                    pause_screen();
                }
            } while (ice_cream != 0);
            break;
        }

        case 0:
            running = 0;
            clear_screen();
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice\n");
            pause_screen();
        }
    }

    // Final pause
    printf("\nPress Enter to close the program...");
    getchar(); // consume leftover newline
    getchar(); // wait for Enter

    return 0;
}
