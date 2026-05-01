#include <stdio.h>         // for carrying out input/output operations
#include <stdlib.h>        //for the system function
#include <limits.h>        // for various data types
#include <stdbool.h>       // for supporting bool data types
#include <string.h>        // for manipulating strings
#include <time.h>          // for time
#include <direct.h>        // For _mkdir on Windows
#include <sys/types.h>     // for mode_t
#include <sys/stat.h>      // for stat
#include <windows.h>       // Include Windows API header
#define BUS_SPEED 40.0     // Speed in km/h
#define TRAIN_SPEED 80.0   // Speed in km/h
#define FLIGHT_SPEED 600.0 // Speed in km/h
#define MAX_ITINERARY 20   // for itineary

#define V 10 // Number of cities
bool visited[V];

#include <windows.h> // For Sleep
#include <stdio.h>

// Make sure this is accessible to all functions
void gotoXY(int x, int y)
{
  COORD coord = {x, y};
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
// Change console text color
void setColor(int color)
{
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void showLoadingBarColored()
{
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  int columns, rows;
  GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
  columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
  rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

  int centerX = columns / 2;
  int centerY = rows / 2;

  const char *steps[] = {
      "Initializing modules...",
      "Loading city database...",
      "Fetching activities...",
      "Finalizing interface..."};

  int numSteps = sizeof(steps) / sizeof(steps[0]);
  int totalProgress = 50;
  int progressPerStep = totalProgress / numSteps;

  system("cls");

  for (int s = 0; s < numSteps; s++)
  {
    system("cls");

    // Yellow text for status
    setColor(14); // Yellow
    gotoXY(centerX - strlen(steps[s]) / 2, centerY - 1);
    printf("%s", steps[s]);

    // Draw progress bar
    setColor(10); // Green
    gotoXY(centerX - 30, centerY + 1);
    printf("Progress: [");

    for (int i = 0; i <= progressPerStep; i++)
    {
      gotoXY(centerX - 21 + i + (s * progressPerStep), centerY + 1);
      printf("#");
      fflush(stdout);
      Sleep(40);
    }

    setColor(14); // Yellow
    gotoXY(centerX + 22, centerY + 1);
    printf("] %d%%", (s + 1) * progressPerStep);
    Sleep(500);
  }

  // Final clean screen
  system("cls");
  setColor(15); // Bright white
  gotoXY(centerX - 12, centerY);
  printf("✔ All systems initialized succesfully!");
  // 🎵 Beep sound at the end
  Beep(1000, 500); // frequency, duration
  Sleep(800);
  system("cls");
}
void pressEnterToContinue()
{
  printf("\n\nPress Enter to continue...");
  getchar();
  getchar();
}
void setConsoleFullColor(WORD wAttributes)
{
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  if (hConsole == INVALID_HANDLE_VALUE)
  {
    printf("Invalid console handle\n");
    return;
  }
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  if (!GetConsoleScreenBufferInfo(hConsole, &csbi))
  {
    printf("GetConsoleScreenBufferInfo failed\n");
    return;
  }
  DWORD consoleSize = csbi.dwSize.X * csbi.dwSize.Y;
  COORD topLeft = {0, 0};
  DWORD charsWritten;
  // Fill console with spaces and set attribute
  FillConsoleOutputCharacter(hConsole, (TCHAR)' ', consoleSize, topLeft, &charsWritten);
  FillConsoleOutputAttribute(hConsole, wAttributes, consoleSize, topLeft, &charsWritten);
  // Set cursor to top-left
  SetConsoleCursorPosition(hConsole, topLeft);
}
char *cities[V] = {
    "Delhi",     // Index 0
    "Mumbai",    // Index 1
    "Chennai",   // Index 2
    "Kolkata",   // Index 3
    "Bangalore", // Index 4
    "Hyderabad", // Index 5
    "Ahmedabad", // Index 6
    "Pune",      // Index 7
    "Jaipur",    // Index 8
    "Lucknow"    // Index 9
};

int graph[V][V] = {
    {0.0, 1394.5, 2361.1, 1492.1, 2136.7, 1731.2, 982.2, 1391.5, 306.6, 554.0},    // Delhi
    {1394.5, 0.0, 1308.9, 1885.7, 985.8, 705.6, 522.7, 152.0, 1169.5, 1562.5},     // Mumbai
    {2361.1, 1308.9, 0.0, 1667.0, 325.1, 630.4, 1820.1, 1164.3, 2073.3, 1924.8},   // Chennai
    {1492.1, 1885.7, 1667.0, 0.0, 1874.8, 1491.2, 2001.6, 1868.8, 1512.0, 1004.8}, // Kolkata
    {2136.7, 985.8, 325.1, 1874.8, 0.0, 574.2, 1560.2, 843.1, 1918.8, 1879.0},     // Bangalore
    {1731.2, 705.6, 630.4, 1491.2, 574.2, 0.0, 700.0, 1500.0, 800.0, 1284.0},      // Hyderabad
    {982.2, 522.7, 1820.1, 2001.6, 1560.2, 700.0, 0.0, 656.9, 658.6, 1171.3},      // Ahmedabad
    {1391.5, 152.0, 1164.3, 1868.8, 843.1, 1500.0, 656.9, 0.0, 1193.1, 1553.4},    // Pune
    {306.6, 1169.5, 2073.3, 1512.0, 1918.8, 800.0, 658.6, 1193.1, 0.0, 576.1},     // Jaipur
    {554.0, 1562.5, 1924.8, 1004.8, 1879.0, 1284.0, 1171.3, 1553.4, 576.1, 0.0}    // Lucknow
};

char *funFacts[V] = {
    "Delhi is known as the 'Capital City of India' and is rich in history, culture, and heritage.",
    "Mumbai is the financial capital of India and is home to Bollywood, the Hindi-language film industry.",
    "Chennai is famous for its classical music and dance, and it's known for its long coastline along the Bay of Bengal.",
    "Kolkata, the 'City of Joy', is known for its colonial architecture, cultural heritage, and literature.",
    "Bangalore is known as the 'Silicon Valley of India' due to its booming tech industry.",
    "Hyderabad is famous for its rich history, including the Charminar, and its delicious biryani.",
    "Ahmedabad is known for its historical monuments, vibrant textile industry, and as the home of Mahatma Gandhi's ashram.",
    "Pune is known for its educational institutions, green spaces, and the famous Osho Ashram.",
    "Jaipur is called the 'Pink City' because of its distinctive pink-colored buildings, and it's rich in Rajasthani culture.",
    "Lucknow is famous for its Nawabi culture, including Mughlai cuisine, chikankari embroidery, and its historical monuments."};

typedef struct
{
  char name[50];
  int price;
} Activity;

Activity activities[V][3] = {
    {{"Red Fort", 1500}, {"India Gate", 1000}, {"Qutub Minar", 1000}},
    {{"Gateway of India", 1200}, {"Marine Drive", 2000}, {"Elephanta Caves", 2500}},
    {{"Marina Beach", 1000}, {"Kapaleeshwarar Temple", 500}, {"Fort St. George", 1000}},
    {{"Victoria Memorial", 1500}, {"Howrah Bridge", 500}, {"Indian Museum", 1000}},
    {{"Lalbagh Botanical Garden", 500}, {"Cubbon Park", 500}, {"Bangalore Palace", 1200}},
    {{"Charminar", 500}, {"Golconda Fort", 1050}, {"Hussain Sagar Lake", 100}},
    {{"Sabarmati Ashram", 1300}, {"Adalaj Stepwell", 1020}, {"Kankaria Lake", 200}},
    {{"Aga Khan Palace", 1000}, {"Shaniwar Wada", 1280}, {"Osho Garden", 500}},
    {{"Hawa Mahal", 500}, {"City Palace", 1000}, {"Amber Fort", 1500}},
    {{"Bara Imambara", 1600}, {"Rumi Darwaza", 1000}, {"British Residency", 1400}}};

// HOTEL.......
typedef struct
{
  char name[30];
  int price;
} Hotel;

// RESTURENT........
typedef struct
{
  char name[30];
  int price;
} Restaurant;

// USER DETAIL.......
typedef struct
{
  char name[50];
  char email[50];
} User;

// REVIEW......
typedef struct
{
  char city[30];
  char userEmail[50];
  char review[200];
} Review;

#define REVIEW_FILE "userdata/reviews.txt"
#define MAX_USERS 100
#define USER_FILE "userdata/users.txt"
#define ADMIN_FILE "userdata/admin.txt"

// Admin structure
typedef struct
{
  char username[50];
  char password[50];
} Admin;

Admin admin = {"gaurav", "gaurav123"}; // Default admin credentials

// Function to ensure the userdata folder exists
void ensureUserdataFolderExists()
{
  struct stat st = {0};
  if (stat("userdata", &st) == -1)
  {
#ifdef _WIN32 // Check if compiling on Windows
    if (_mkdir("userdata") == -1)
    {
      perror("Error creating directory");
    }
#else // POSIX systems
    if (mkdir("userdata", 0700) == -1)
    {
      perror("Error creating directory");
    }
#endif
  }
}

// Function to save admin credentials
void saveAdminCredentials()
{
  FILE *fp = fopen(ADMIN_FILE, "w");
  if (fp)
  {
    fprintf(fp, "%s,%s\n", admin.username, admin.password);
    fclose(fp);
  }
  else
  {
    perror("Error saving admin credentials");
  }
}

// Function to load admin credentials
void loadAdminCredentials()
{
  FILE *fp = fopen(ADMIN_FILE, "r");
  if (fp)
  {
    fscanf(fp, "%[^,],%s\n", admin.username, admin.password);
    fclose(fp);
  }
  else
  {
    // If file doesn't exist, create with default credentials
    saveAdminCredentials();
  }
}

// Function to change admin password
void changeAdminPassword()
{
  char newPassword[50];
  printf("Enter new admin password: ");
  scanf(" %[^\n]", newPassword);
  strcpy(admin.password, newPassword);
  saveAdminCredentials();
  printf("Admin password changed successfully!\n");
  pressEnterToContinue();
}

// Admin login function
bool adminLogin()
{
  char username[50], password[50];
  printf("Admin Username: ");
  scanf(" %[^\n]", username);
  printf("Admin Password: ");
  scanf(" %[^\n]", password);

  if (strcmp(username, admin.username) == 0 && strcmp(password, admin.password) == 0)
  {
    return true;
  }
  return false;
}

// Admin menu
void adminMenu()
{
  int choice;
  do
  {

    system("cls");
    printf("\n============= ADMIN MENU ============\n");
    printf("1. View All Users\n");
    printf("2. View All Reviews\n");
    printf("3. Change Admin Password\n");
    printf("4. View System Statistics\n");
    printf("5. Logout\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
    {
      // View all users
      system("cls");
      printf("\n=== Registered Users ===\n");
      FILE *fp = fopen(USER_FILE, "r");
      if (!fp)
      {
        printf("No users registered yet.\n");
      }
      else
      {
        char name[50], email[50];
        int count = 0;
        while (fscanf(fp, "%[^,],%s\n", name, email) == 2)
        {
          printf("%d. %s (%s)\n", ++count, name, email);
        }
        fclose(fp);
        printf("\nTotal users: %d\n", count);
      }
      pressEnterToContinue();
      break;
    }
    case 2:
    {
      // View all reviews
      system("cls");
      printf("\n=== All Reviews ===\n");
      FILE *fp = fopen(REVIEW_FILE, "r");
      if (!fp)
      {
        printf("No reviews available yet.\n");
      }
      else
      {
        char city[30], email[50], review[200];
        int count = 0;
        while (fscanf(fp, "%[^|]|%[^|]|%[^\n]\n", city, email, review) == 3)
        {
          printf("%d. %s - %s: %s\n", ++count, city, email, review);
        }
        fclose(fp);
        printf("\nTotal reviews: %d\n", count);
      }
      pressEnterToContinue();
      break;
    }
    case 3:
      changeAdminPassword();
      break;
    case 4:
    {
      // System statistics
      system("cls");
      printf("\n=== System Statistics ===\n");

      // Count users
      FILE *userFile = fopen(USER_FILE, "r");
      int userCount = 0;
      if (userFile)
      {
        char line[100];
        while (fgets(line, sizeof(line), userFile))
        {
          userCount++;
        }
        fclose(userFile);
      }

      // Count reviews
      FILE *reviewFile = fopen(REVIEW_FILE, "r");
      int reviewCount = 0;
      if (reviewFile)
      {
        char line[300];
        while (fgets(line, sizeof(line), reviewFile))
        {
          reviewCount++;
        }
        fclose(reviewFile);
      }

      printf("Registered Users: %d\n", userCount);
      printf("Total Reviews: %d\n", reviewCount);
      printf("Cities in Database: %d\n", V);

      pressEnterToContinue();
      break;
    }
    case 5:
      return; // Logout
    default:
      printf("Invalid choice. Please try again.\n");
      pressEnterToContinue();
    }
  } while (choice != 5);
}

// CUSTUMER SUPPORT FUNCTION......
void showCustomerSupport()
{
  printf("\n-- Customer Support --\n");
  printf("For assistance with this Travel Planner, please contact us at:\n");
  printf("Email: support@travelplanner.com\n");
  printf("Phone: +91-9872645328\n");
  printf("Website: www.travelplanner.com/support\n");
  printf("Thank you for choosing our service! Press Enter to return to menu...");
  while (getchar() != '\n')
    ;
  getchar();
}

// Function to show directions via Google Maps URL
void showDirections(const char *src, const char *dest)
{
  char destEncoded[256];
  char srcEncoded[256];

  int j = 0;
  for (int i = 0; src[i] != '\0' && j < sizeof(srcEncoded) - 1; i++)
  {
    if (src[i] == ' ')
    {
      srcEncoded[j++] = '+';
    }
    else
    {
      srcEncoded[j++] = src[i];
    }
  }
  srcEncoded[j] = '\0';
  j = 0;
  for (int i = 0; dest[i] != '\0' && j < sizeof(destEncoded) - 1; i++)
  {
    if (dest[i] == ' ')
    {
      destEncoded[j++] = '+';
    }
    else
    {
      destEncoded[j++] = dest[i];
    }
  }
  destEncoded[j] = '\0';
  printf("To get directions from %s to %s, open the following URL in your browser:\n", src, dest);
  printf("https://www.google.com/maps/dir/%s/%s\n\n", srcEncoded, destEncoded);
}

// Function to register a new user
void registerUser()
{
  FILE *fp = fopen(USER_FILE, "a");
  if (!fp)
  {
    printf("Error opening file for registration.\n");
    return;
  }

  char name[50], email[50];
  printf("Enter your name: ");
  scanf(" %[^\n]", name);
  printf("Enter your email: ");
  scanf(" %[^\n]", email);

  // Check if user already exists
  FILE *check = fopen(USER_FILE, "r");
  char existingName[50], existingEmail[50];
  while (fscanf(check, "%[^,],%s\n", existingName, existingEmail) == 2)
  {
    if (strcmp(existingEmail, email) == 0)
    {
      printf("User with this email already exists.\n");
      fclose(check);
      fclose(fp);
      return;
    }
  }
  fclose(check);

  fprintf(fp, "%s,%s\n", name, email);
  fclose(fp);
  printf("User registered successfully!\n");
}

// Function to log in an existing user
bool loginUser(User *loggedInUser)
{
  char email[50];
  printf("Enter your email to log in: ");
  scanf(" %[^\n]", email);

  FILE *fp = fopen(USER_FILE, "r");
  if (!fp)
  {
    printf("Error opening file for login.\n");
    return false;
  }

  char name[50], storedEmail[50];
  while (fscanf(fp, "%[^,],%s\n", name, storedEmail) == 2)
  {
    if (strcmp(email, storedEmail) == 0)
    {
      strcpy(loggedInUser->name, name);
      strcpy(loggedInUser->email, storedEmail);
      fclose(fp);
      printf("Welcome back, %s!\n", name);
      return true;
    }
  }

  fclose(fp);
  printf("No user found with this email. Please register first.\n");
  return false;
}

Hotel hotels[V][2] = {
    {{"Hotel D1", 3000}, {"Hotel D2", 5000}},
    {{"Hotel M1", 3500}, {"Hotel M2", 6000}},
    {{"Hotel C1", 2000}, {"Hotel C2", 4500}},
    {{"Hotel K1", 2500}, {"Hotel K2", 4000}},
    {{"Hotel B1", 3000}, {"Hotel B2", 5500}},
    {{"Hotel H1", 2700}, {"Hotel H2", 5000}},
    {{"Hotel A1", 3200}, {"Hotel A2", 5800}},
    {{"Hotel P1", 2900}, {"Hotel P2", 4700}},
    {{"Hotel J1", 2400}, {"Hotel J2", 3900}},
    {{"Hotel L1", 3100}, {"Hotel L2", 5300}}};

Restaurant restaurants[V][2] = {
    {{"Rest D1", 500}, {"Rest D2", 1000}},
    {{"Rest M1", 600}, {"Rest M2", 1100}},
    {{"Rest C1", 400}, {"Rest C2", 900}},
    {{"Rest K1", 450}, {"Rest K2", 950}},
    {{"Rest B1", 500}, {"Rest B2", 1000}},
    {{"Rest H1", 470}, {"Rest H2", 980}},
    {{"Rest A1", 530}, {"Rest A2", 1020}},
    {{"Rest P1", 490}, {"Rest P2", 970}},
    {{"Rest J1", 420}, {"Rest J2", 890}},
    {{"Rest L1", 510}, {"Rest L2", 1010}}};

int minDistance(int dist[], bool visited[])
{
  int min = INT_MAX, min_index;
  for (int v = 0; v < V; v++)
    if (!visited[v] && dist[v] <= min)
      min = dist[v], min_index = v;
  return min_index;
}

void showOptions(int dest, int hotelBudget, int foodBudget)
{
  printf("\nAvailable Hotels in %s within Rs%d budget:\n", cities[dest], hotelBudget);
  bool hotelFound = false;
  for (int i = 0; i < 2; i++)
  {
    if (hotels[dest][i].price <= hotelBudget)
    {
      printf("- %s (Rs %d)\n", hotels[dest][i].name, hotels[dest][i].price);
      hotelFound = true;
    }
  }
  if (!hotelFound)
    printf("No hotels available within Rs %d budget.\n", hotelBudget);

  printf("\nAvailable Restaurants in %s within Rs %d budget:\n", cities[dest], foodBudget);
  bool restaurantFound = false;
  for (int i = 0; i < 2; i++)
  {
    if (restaurants[dest][i].price <= foodBudget)
    {
      printf("- %s (Rs %d)\n", restaurants[dest][i].name, restaurants[dest][i].price);
      restaurantFound = true;
    }
  }
  if (!restaurantFound)
    printf("No restaurants available within Rs %d budget.\n", foodBudget);
}
void showActivities(int city)
{
  printf("\nAvailable Activities in %s:\n", cities[city]);
  for (int i = 0; i < 3; i++)
  {
    printf("%d. %s (Rs %d)\n", i + 1, activities[city][i].name, activities[city][i].price);
  }

  int choice;
  printf("Choose an activity (1-3): ");
  scanf("%d", &choice);

  if (choice >= 1 && choice <= 3)
  {
    Activity selected = activities[city][choice - 1];
    printf("You chose to visit: %s. Estimated cost: Rs %d\n", selected.name, selected.price);
  }
  else
  {
    printf("Invalid choice. Skipping activity selection.\n");
  }
}

// Function to generate a timestamped filename
void getTimestampFilename(const char *prefix, const char *ext, char *out)
{
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  char timestamp[64];
  strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", t);
  sprintf(out, "%s_%s.%s", prefix, timestamp, ext);
}

void dijkstra(int src, int dest)
{
  int dist[V], parent[V];
  bool visited[V] = {false};

  // Initialize distances and parent array
  for (int i = 0; i < V; i++)
  {
    dist[i] = INT_MAX;
    parent[i] = -1;
  }
  dist[src] = 0;

  // Dijkstra's algorithm
  for (int count = 0; count < V - 1; count++)
  {
    int u = minDistance(dist, visited);
    visited[u] = true;

    for (int v = 0; v < V; v++)
    {
      if (!visited[v] && graph[u][v] && dist[u] != INT_MAX &&
          dist[u] + graph[u][v] < dist[v])
      {
        dist[v] = dist[u] + graph[u][v];
        parent[v] = u;
      }
    }
  }

  int fare = dist[dest] * 11;
  printf("\nShortest Distance from %s to %s is %d km\n", cities[src], cities[dest], dist[dest]);
  printf("Estimated fare at Rs 11/km: Rs %d\n", fare);
  printf("Route: ");

  int path[100], idx = 0, crawl = dest;
  while (crawl != -1)
  {
    path[idx++] = crawl;
    crawl = parent[crawl];
  }
  for (int i = idx - 1; i >= 0; i--)
  {
    printf("%s", cities[path[i]]);
    if (i > 0)
      printf(" -> ");
  }
  printf("\n");

  // Ensure userdata folder exists
  ensureUserdataFolderExists();

  // Generate timestamped filename inside userdata
  char filename[100], temp[100];
  getTimestampFilename("route", "txt", temp);
  sprintf(filename, "userdata/%s", temp);         // Ensure the file path is correct
  printf("Saving route to file: %s\n", filename); // Debug statement

  // Save to file
  FILE *fp = fopen(filename, "w");
  if (fp)
  {
    fprintf(fp, "Shortest Distance from %s to %s is %d km\n", cities[src], cities[dest], dist[dest]);
    fprintf(fp, "Estimated fare: Rs %d\n", fare);
    fprintf(fp, "Route: ");
    for (int i = idx - 1; i >= 0; i--)
    {
      fprintf(fp, "%s", cities[path[i]]);
      if (i > 0)
        fprintf(fp, " -> ");
    }
    fprintf(fp, "\n");
    fclose(fp);
    printf("Route saved to '%s'.\n", filename);
  }
  else
  {
    perror("Error opening file for writing"); // Error handling
  }
}

bool visitedTSP[V];
int tspPath[V], minTSPPath[V], minTSPCost = INT_MAX, tspStart;

void tsp(int count, int cost, int current)
{
  if (count == V && graph[current][tspStart])
  {
    int total = cost + graph[current][tspStart];
    if (total < minTSPCost)
    {
      minTSPCost = total;
      memcpy(minTSPPath, tspPath, sizeof(tspPath));
    }
    return;
  }
  for (int i = 0; i < V; i++)
  {
    if (!visitedTSP[i] && graph[current][i])
    {
      visitedTSP[i] = true;
      tspPath[count] = i;
      tsp(count + 1, cost + graph[current][i], i);
      visitedTSP[i] = false;
    }
  }
}

void solveTSP(int start)
{
  tspStart = start;
  minTSPCost = INT_MAX;
  memset(visitedTSP, 0, sizeof(visitedTSP));
  visitedTSP[start] = true;
  tspPath[0] = start;
  tsp(1, 0, start);

  int fare = minTSPCost * 11;
  printf("\nOptimal TSP Route:\n");
  for (int i = 0; i < V; i++)
  {
    printf("%s -> ", cities[minTSPPath[i]]);
  }
  printf("%s\nTotal Distance: %d km\nFare: Rs %d\n", cities[start], minTSPCost, fare);

  // Ensure the userdata folder exists
  ensureUserdataFolderExists();

  // Prepare timestamped filename inside userdata folder
  char filename[100], temp[100];
  getTimestampFilename("tsp_route", "txt", temp);
  sprintf(filename, "userdata/tsp_route%s", temp);    // Ensure the file path is correct
  printf("Saving TSP route to file: %s\n", filename); // Debug statement

  // Write to file
  FILE *fp = fopen(filename, "w");
  if (fp)
  {
    fprintf(fp, "Optimal TSP Route:\n");
    for (int i = 0; i < V; i++)
    {
      fprintf(fp, "%s -> ", cities[minTSPPath[i]]);
    }
    fprintf(fp, "%s\nTotal Distance: %d km\nFare: Rs %d\n", cities[start], minTSPCost, fare);
    fclose(fp);
    printf("TSP route saved to '%s'.\n", filename);
  }
  else
  {
    perror("Error opening file for writing"); // Error handling
  }
}

void tspNearestNeighbor(int start)
{
  memset(visited, 0, sizeof(visited));
  int currentCity = start;
  int totalDistance = 0;
  visited[currentCity] = true;
  tspPath[0] = currentCity;
  int pathIndex = 1;

  for (int i = 0; i < V - 1; i++)
  {
    int nearestCity = -1;
    int nearestDistance = INT_MAX;

    for (int j = 0; j < V; j++)
    {
      if (!visited[j] && graph[currentCity][j] < nearestDistance)
      {
        nearestDistance = graph[currentCity][j];
        nearestCity = j;
      }
    }

    if (nearestCity != -1)
    {
      visited[nearestCity] = true;
      tspPath[pathIndex++] = nearestCity;
      totalDistance += nearestDistance;
      currentCity = nearestCity;
    }
  }

  totalDistance += graph[currentCity][start]; // Return to start
  printf("\nNearest Neighbor TSP Route:\n");
  for (int i = 0; i < V; i++)
  {
    printf("%s", cities[tspPath[i]]);
    if (i < V - 1)
    {
      printf(" -> ");
    }
  }
  printf("\nTotal Distance: %d km\nFare: Rs %d\n", totalDistance, totalDistance * 11);

  // Ensure the userdata folder exists
  ensureUserdataFolderExists();

  // Prepare timestamped filename inside userdata folder
  char filename[100], temp[100];
  getTimestampFilename("nearest_neighbor_tsp_route", "txt", temp);
  sprintf(filename, "userdata/%s", temp);
  printf("Saving nearest neighbor TSP route to file: %s\n", filename); // Debug statement

  // Write to file
  FILE *fp = fopen(filename, "w");
  if (fp)
  {
    fprintf(fp, "Nearest Neighbor TSP Route:\n");
    for (int i = 0; i < V; i++)
    {
      fprintf(fp, "%s", cities[tspPath[i]]);
      if (i < V - 1)
      {
        fprintf(fp, " -> ");
      }
    }
    fprintf(fp, "\nTotal Distance: %d km\nFare: Rs %d\n", totalDistance, totalDistance * 11);
    fclose(fp);
    printf("Nearest neighbor TSP route saved to '%s'.\n", filename);
  }
  else
  {
    perror("Error opening file for writing"); // Error handling
  }
}

// Brute Force TSP (already similar to your solveTSP function)
void bruteForceTSP(int graph[V][V], int start)
{
  tspStart = start;
  for (int i = 0; i < V; i++)
    visitedTSP[i] = false;
  visitedTSP[start] = true;
  tspPath[0] = start;
  tsp(1, 0, start);

  printf("\nTSP (Brute Force) Route from %s:\n", cities[start]);
  for (int i = 0; i < V; i++)
  {
    printf("%s -> ", cities[minTSPPath[i]]);
  }
  printf("%s\nTotal Distance: %d km\n", cities[start], minTSPCost);
  printf("Estimated round-trip fare: Rs %d\n", minTSPCost * 11);

  // Open the file in the userdata folder
  char filename[100];
  sprintf(filename, "userdata/tsp_brute.txt"); // Specify the path to the userdata folder
  FILE *fp = fopen(filename, "w");
  if (fp != NULL)
  {
    fprintf(fp, "TSP (Brute Force) Route from %s:\n", cities[start]);
    for (int i = 0; i < V; i++)
    {
      fprintf(fp, "%s -> ", cities[minTSPPath[i]]);
    }
    fprintf(fp, "%s\nTotal Distance: %d km\n", cities[start], minTSPCost);
    fprintf(fp, "Estimated round-trip fare: Rs %d\n", minTSPCost * 11);
    fclose(fp);
    printf("Route saved to '%s'.\n", filename); // Confirmation message
  }
  else
  {
    perror("Error opening file for writing"); // Error handling
  }
}

// Itinerary related code
typedef struct
{
  int cityIndex;
  int hotelIndex;
  int restaurantIndex;
  int activityIndex;
  int transportMode;
  float transportFare;
  float transportTime;
} ItineraryEntry;

typedef struct
{
  ItineraryEntry entries[MAX_ITINERARY];
  int count;
} Itinerary;

void initItinerary(Itinerary *it)
{
  it->count = 0;
}

void addItineraryEntry(Itinerary *it, int city, int hotel, int restaurant, int activity, int transportMode, float fare, float timeTaken)
{
  if (it->count >= MAX_ITINERARY)
  {
    printf("Itinerary full, cannot add more entries.\n");
    return;
  }
  it->entries[it->count].cityIndex = city;
  it->entries[it->count].hotelIndex = hotel;
  it->entries[it->count].restaurantIndex = restaurant;
  it->entries[it->count].activityIndex = activity;
  it->entries[it->count].transportMode = transportMode;
  it->entries[it->count].transportFare = fare;
  it->entries[it->count].transportTime = timeTaken;
  it->count++;
}

void displayTransportMode(int mode)
{
  switch (mode)
  {
  case 1:
    printf("Bus");
    break;
  case 2:
    printf("Train");
    break;
  case 3:
    printf("Flight");
    break;
  default:
    printf("Unknown");
    break;
  }
}

void showItinerary(Itinerary *it)
{
  if (it->count == 0)
  {
    printf("Your itinerary is empty.\n");
    return;
  }

  printf("\n=== YOUR TRAVEL ITINERARY ===\n");
  printf("Total destinations: %d\n\n", it->count);

  float totalCost = 0;
  float totalTime = 0;

  for (int i = 0; i < it->count; i++)
  {
    ItineraryEntry *entry = &it->entries[i];

    printf("Destination %d: %s\n", i + 1, cities[entry->cityIndex]);
    printf("------------------------------\n");

    // Hotel
    if (entry->hotelIndex != -1)
    {
      printf("Hotel: %s (Rs %d)\n",
             hotels[entry->cityIndex][entry->hotelIndex].name,
             hotels[entry->cityIndex][entry->hotelIndex].price);
      totalCost += hotels[entry->cityIndex][entry->hotelIndex].price;
    }

    // Restaurant
    if (entry->restaurantIndex != -1)
    {
      printf("Restaurant: %s (Rs %d)\n",
             restaurants[entry->cityIndex][entry->restaurantIndex].name,
             restaurants[entry->cityIndex][entry->restaurantIndex].price);
      totalCost += restaurants[entry->cityIndex][entry->restaurantIndex].price;
    }

    // Activity
    if (entry->activityIndex != -1)
    {
      printf("Activity: %s (Rs %d)\n",
             activities[entry->cityIndex][entry->activityIndex].name,
             activities[entry->cityIndex][entry->activityIndex].price);
      totalCost += activities[entry->cityIndex][entry->activityIndex].price;
    }

    // Transport
    if (i > 0)
    {
      printf("Transport from %s: ", cities[it->entries[i - 1].cityIndex]);
      displayTransportMode(entry->transportMode);
      printf(" (Rs %.2f, %.2f hours)\n", entry->transportFare, entry->transportTime);
      totalCost += entry->transportFare;
      totalTime += entry->transportTime;
    }

    printf("\n");
  }

  printf("=== SUMMARY ===\n");
  printf("Total Estimated Cost: Rs %.2f\n", totalCost);
  printf("Total Travel Time: %.2f hours\n", totalTime);
}

void saveItineraryToFile(Itinerary *it, const char *filename)
{
  FILE *fp = fopen(filename, "w");
  if (!fp)
  {
    printf("Error saving itinerary to file.\n");
    return;
  }
  fprintf(fp, "=== TRAVEL ITINERARY ===\n");
  fprintf(fp, "Total destinations: %d\n\n", it->count);

  float totalCost = 0;
  float totalTime = 0;

  for (int i = 0; i < it->count; i++)
  {
    ItineraryEntry *entry = &it->entries[i];

    fprintf(fp, "Destination %d: %s\n", i + 1, cities[entry->cityIndex]);
    fprintf(fp, "------------------------------\n");

    // Hotel
    if (entry->hotelIndex != -1)
    {
      fprintf(fp, "Hotel: %s (Rs %d)\n",
              hotels[entry->cityIndex][entry->hotelIndex].name,
              hotels[entry->cityIndex][entry->hotelIndex].price);
      totalCost += hotels[entry->cityIndex][entry->hotelIndex].price;
    }

    // Restaurant
    if (entry->restaurantIndex != -1)
    {
      fprintf(fp, "Restaurant: %s (Rs %d)\n",
              restaurants[entry->cityIndex][entry->restaurantIndex].name,
              restaurants[entry->cityIndex][entry->restaurantIndex].price);
      totalCost += restaurants[entry->cityIndex][entry->restaurantIndex].price;
    }

    // Activity
    if (entry->activityIndex != -1)
    {
      fprintf(fp, "Activity: %s (Rs %d)\n",
              activities[entry->cityIndex][entry->activityIndex].name,
              activities[entry->cityIndex][entry->activityIndex].price);
      totalCost += activities[entry->cityIndex][entry->activityIndex].price;
    }

    // Transport
    if (i > 0)
    {
      fprintf(fp, "Transport from %s: ", cities[it->entries[i - 1].cityIndex]);
      switch (entry->transportMode)
      {
      case 1:
        fprintf(fp, "Bus");
        break;
      case 2:
        fprintf(fp, "Train");
        break;
      case 3:
        fprintf(fp, "Flight");
        break;
      default:
        fprintf(fp, "Unknown");
        break;
      }
      fprintf(fp, " (Rs %.2f, %.2f hours)\n", entry->transportFare, entry->transportTime);
      totalCost += entry->transportFare;
      totalTime += entry->transportTime;
    }

    fprintf(fp, "\n");
  }

  fprintf(fp, "=== SUMMARY ===\n");
  fprintf(fp, "Total Estimated Cost: Rs %.2f\n", totalCost);
  fprintf(fp, "Total Travel Time: %.2f hours\n", totalTime);

  fclose(fp);
  printf("Itinerary saved to %s\n", filename);
}

void addReview(User *user)
{
  printf("\nAvailable Cities for Review:\n");
  for (int i = 0; i < V; i++)
  {
    printf("%d. %s\n", i + 1, cities[i]);
  }
  int cityChoice;
  printf("Select city (1-%d): ", V);
  scanf("%d", &cityChoice);

  if (cityChoice < 1 || cityChoice > V)
  {
    printf("Invalid city selection.\n");
    return;
  }

  printf("Enter your review for %s (max 200 characters): ", cities[cityChoice - 1]);
  char review[200];
  getchar(); // Clear input buffer
  fgets(review, sizeof(review), stdin);
  review[strcspn(review, "\n")] = '\0'; // Remove newline

  // Save review to file
  FILE *fp = fopen(REVIEW_FILE, "a");
  if (fp)
  {
    fprintf(fp, "%s|%s|%s\n", cities[cityChoice - 1], user->email, review);
    fclose(fp);
    printf("Thank you for your review!\n");
  }
  else
  {
    printf("Error saving review.\n");
  }
}

void viewReviews()
{
  FILE *fp = fopen(REVIEW_FILE, "r");
  if (!fp)
  {
    printf("No reviews available yet.\n");
    return;
  }
  printf("\n=== TRAVEL REVIEWS ===\n");
  char city[30], email[50], review[200];
  int count = 0;

  while (fscanf(fp, "%[^|]|%[^|]|%[^\n]\n", city, email, review) == 3)
  {
    
    printf("\nCity: %s\n", city);
    printf("User: %s\n", email);
    printf("Review: %s\n", review);
    count++;
  }

  if (count == 0)
  {
    printf("No reviews found.\n");
  }
  else
  {
    printf("\nTotal reviews: %d\n", count);
  }

  fclose(fp);
}

void calculateTransport(int src, int dest, int *mode, float *fare, float *time)
{
  float distance = graph[src][dest];
  printf("\nSelect Transport Mode:\n");
  printf("1. Bus (Rs 1.5/km, %.1f km/h)\n", BUS_SPEED);
  printf("2. Train (Rs 2.5/km, %.1f km/h)\n", TRAIN_SPEED);
  printf("3. Flight (Rs 7.0/km, %.1f km/h)\n", FLIGHT_SPEED);
  printf("Enter choice (1-3): ");
  scanf("%d", mode);

  switch (*mode)
  {
  case 1:
    *fare = distance * 1.5;
    *time = distance / BUS_SPEED;
    break;
  case 2:
    *fare = distance * 2.5;
    *time = distance / TRAIN_SPEED;
    break;
  case 3:
    *fare = distance * 7.0;
    *time = distance / FLIGHT_SPEED;
    break;
  default:
    printf("Invalid choice, defaulting to train.\n");
    *mode = 2;
    *fare = distance * 2.5;
    *time = distance / TRAIN_SPEED;
  }
}

void mainMenu(User *user)
{
  int x = 30, y = 8;
  Itinerary itinerary;
  initItinerary(&itinerary);
  int choice;
  do
  {
    system("cls");
    gotoXY(x, y++);
    printf("\n========== TRAVEL PLANNER ==========\n");
    gotoXY(x, y++);
    printf("1. Plan a Trip\n");
    gotoXY(x, y++);
    printf("2. View/Edit Itinerary\n");
    gotoXY(x, y++);
    printf("3. Find Shortest Route Between Cities\n");
    gotoXY(x, y++);
    printf("4. Solve Traveling Salesman Problem\n");
    gotoXY(x, y++);
    printf("5. View City Information\n");
    gotoXY(x, y++);
    printf("6. Write a Review\n");
    gotoXY(x, y++);
    printf("7. Read Reviews\n");
    gotoXY(x, y++);
    printf("8. Customer Support\n");
    gotoXY(x, y++);
    printf("9. Logout\n");
    gotoXY(x, y++);
    printf("===================================\n");
    gotoXY(x, y++);
    printf("Enter your choice: ");
    gotoXY(x, y++);
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
    {
      // Plan a Trip
      system("cls");
      gotoXY(x, y++);
      printf("\n=== PLAN A TRIP ===\n");

      // Select destination city
      gotoXY(x, y++);
      printf("\nAvailable Cities:\n");
      for (int i = 0; i < V; i++)
      {
        printf("%d. %s\n", i + 1, cities[i]);
      }

      int cityChoice;
      gotoXY(x, y++);
      printf("Select destination city (1-%d): ", V);
      scanf("%d", &cityChoice);

      if (cityChoice < 1 || cityChoice > V)
      {
        printf("Invalid city selection.\n");
        pressEnterToContinue();
        break;
      }

      int cityIndex = cityChoice - 1;

      // Select hotel
      printf("\nAvailable Hotels in %s:\n", cities[cityIndex]);
      for (int i = 0; i < 2; i++)
      {
        printf("%d. %s (Rs %d)\n", i + 1,
               hotels[cityIndex][i].name,
               hotels[cityIndex][i].price);
      }
      printf("0. Skip hotel\n");
      printf("Select hotel (0-2): ");
      int hotelChoice;
      scanf("%d", &hotelChoice);
      int hotelIndex = (hotelChoice >= 1 && hotelChoice <= 2) ? hotelChoice - 1 : -1;

      // Select restaurant
      printf("\nAvailable Restaurants in %s:\n", cities[cityIndex]);
      for (int i = 0; i < 2; i++)
      {
        printf("%d. %s (Rs %d)\n", i + 1,
               restaurants[cityIndex][i].name,
               restaurants[cityIndex][i].price);
      }
      printf("0. Skip restaurant\n");
      printf("Select restaurant (0-2): ");
      int restaurantChoice;
      scanf("%d", &restaurantChoice);
      int restaurantIndex = (restaurantChoice >= 1 && restaurantChoice <= 2) ? restaurantChoice - 1 : -1;

      // Select activity
      printf("\nAvailable Activities in %s:\n", cities[cityIndex]);
      for (int i = 0; i < 3; i++)
      {
        printf("%d. %s (Rs %d)\n", i + 1,
               activities[cityIndex][i].name,
               activities[cityIndex][i].price);
      }
      printf("0. Skip activity\n");
      printf("Select activity (0-3): ");
      int activityChoice;
      scanf("%d", &activityChoice);
      int activityIndex = (activityChoice >= 1 && activityChoice <= 3) ? activityChoice - 1 : -1;

      // Calculate transport if not first city
      int transportMode = 0;
      float transportFare = 0, transportTime = 0;

      if (itinerary.count > 0)
      {
        int prevCity = itinerary.entries[itinerary.count - 1].cityIndex;
        calculateTransport(prevCity, cityIndex, &transportMode, &transportFare, &transportTime);
      }

      // Add to itinerary
      addItineraryEntry(&itinerary, cityIndex, hotelIndex, restaurantIndex,
                        activityIndex, transportMode, transportFare, transportTime);

      printf("\nDestination added to itinerary!\n");
      pressEnterToContinue();
      break;
    }

    case 2:
    {
      // View/Edit Itinerary
      system("cls");
      gotoXY(x, y++);
      printf("\n=== YOUR ITINERARY ===\n");
      showItinerary(&itinerary);

      gotoXY(x, y++);
      printf("\nOptions:\n");
      gotoXY(x, y++);
      printf("1. Save itinerary to file\n");
      gotoXY(x, y++);
      printf("2. Clear itinerary\n");
      gotoXY(x, y++);
      printf("3. Back to menu\n");
      gotoXY(x, y++);
      printf("Enter choice: ");
      int subChoice;
      scanf("%d", &subChoice);

      switch (subChoice)
      {
      case 1:
      {
        char filename[100];
        printf("Enter filename to save (without extension): ");
        scanf("%s", filename);
        strcat(filename, ".txt");
        saveItineraryToFile(&itinerary, filename);
        pressEnterToContinue();
        break;
      }
      case 2:
      gotoXY(x, y++);
        initItinerary(&itinerary);
        printf("Itinerary cleared.\n");
        pressEnterToContinue();
        break;
      case 3:
        break;
      default:
        printf("Invalid choice.\n");
        pressEnterToContinue();
      }
      break;
    }

    case 3:
    {
      // Find Shortest Route
      system("cls");
      printf("\n=== SHORTEST ROUTE ===\n");
      printf("Available Cities:\n");
      for (int i = 0; i < V; i++)
      {
        printf("%d. %s\n", i + 1, cities[i]);
      }

      int src, dest;
      gotoXY(x, y++);
      printf("Select source city (1-%d): ", V);
      scanf("%d", &src);
      gotoXY(x, y++);
      printf("Select destination city (1-%d): ", V);
      scanf("%d", &dest);

      if (src < 1 || src > V || dest < 1 || dest > V)
      {
        printf("Invalid city selection.\n");
      }
      else
      {
        gotoXY(x, y++);
        dijkstra(src - 1, dest - 1);
        gotoXY(x, y++);
        showDirections(cities[src - 1], cities[dest - 1]);
      }
      pressEnterToContinue();
      break;
    }

    case 4:
    {
      // Solve TSP
      system("cls");
      gotoXY(x, y++);
      printf("\n=== TRAVELING SALESMAN PROBLEM ===\n");
      gotoXY(x, y++);
      printf("Available Cities:\n");
      for (int i = 0; i < V; i++)
      {
        printf("%d. %s\n", i + 1, cities[i]);
      }

      int startCity;
      gotoXY(x, y++);
      printf("Select starting city (1-%d): ", V);
      scanf("%d", &startCity);

      if (startCity < 1 || startCity > V)
      {
        printf("Invalid city selection.\n");
      }
      else
      {
        printf("\nSelect algorithm:\n");
        gotoXY(x, y++);
        printf("1. Brute Force (Exact but slow)\n");
        gotoXY(x, y++);
        printf("2. Nearest Neighbor (Fast approximation)\n");
        gotoXY(x, y++);
        printf("Enter choice: ");
        gotoXY(x, y++);
        int algoChoice;
        scanf("%d", &algoChoice);

        if (algoChoice == 1)
        {
          gotoXY(x, y++);
          bruteForceTSP(graph, startCity - 1);
        }
        else if (algoChoice == 2)
        {
          gotoXY(x, y++);
          tspNearestNeighbor(startCity - 1);
        }
        else
        {
          printf("Invalid choice.\n");
        }
      }
      pressEnterToContinue();
      break;
    }

    case 5:
    {
      // View City Information
      system("cls");
      gotoXY(x, y++);
      printf("\n=== CITY INFORMATION ===\n");
      gotoXY(x, y++);
      printf("Available Cities:\n");
      for (int i = 0; i < V; i++)
      {
        printf("%d. %s\n", i + 1, cities[i]);
      }

      int cityChoice;
      gotoXY(x, y++);
      printf("Select city (1-%d): ", V);
      scanf("%d", &cityChoice);

      if (cityChoice >= 1 && cityChoice <= V)
      {
        system("cls");
        printf("\n=== %s ===\n", cities[cityChoice - 1]);
        printf("\nFun Fact: %s\n", funFacts[cityChoice - 1]);

        gotoXY(x, y++);
        printf("\nPopular Hotels:\n");
        for (int i = 0; i < 2; i++)
        {
          printf("- %s (Rs %d)\n",
                 hotels[cityChoice - 1][i].name,
                 hotels[cityChoice - 1][i].price);
        }
        gotoXY(x, y++);
        printf("\nPopular Restaurants:\n");
        for (int i = 0; i < 2; i++)
        {
          printf("- %s (Rs %d)\n",
                 restaurants[cityChoice - 1][i].name,
                 restaurants[cityChoice - 1][i].price);
        }
        gotoXY(x, y++);
        printf("\nTop Activities:\n");
      
        for (int i = 0; i < 3; i++)
        {
          printf("- %s (Rs %d)\n",
                 activities[cityChoice - 1][i].name,
                 activities[cityChoice - 1][i].price);
        }
      }
      else
      {
        printf("Invalid city selection.\n");
      }
      pressEnterToContinue();
      break;
    }

    case 6:
      // Write a Review
      addReview(user);
      gotoXY(x, y++);
      pressEnterToContinue();
      break;

    case 7:
      // Read Reviews
      viewReviews();
      gotoXY(x, y++);
      pressEnterToContinue();
      break;

    case 8:
      // Customer Support
      showCustomerSupport();
      gotoXY(x, y++);
      break;

    case 9:
      // Logout
      printf("Logging out...\n");
      break;

    default:
      printf("Invalid choice. Please try again.\n");
      pressEnterToContinue();
    }
  } while (choice != 9);
}

void welcomeScreen()
{
  int x = 25, y = 5;
  system("cls");
  setConsoleFullColor(BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

  printf("\n\n\n");
  gotoXY(30, 4);
  printf("========================================");
  gotoXY(30, 5);
  printf("         WELCOME TO TRAVEL PLANNER      ");
  gotoXY(30, 6);
  printf("========================================");

  Sleep(1000);
  system("cls");
}
void setupConsole()
{
  // Set console title
  system("title Travel Planner");

  // Set console colors (E0 = cream-like background, black text)
  system("color E0");

  // Resize console window
  HWND console = GetConsoleWindow();
  MoveWindow(console, 350, 100, 800, 500, TRUE); // X, Y, Width, Height

  // Optional: set buffer size to avoid scrollbars
  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD bufferSize = {100, 30}; // width, height
  SetConsoleScreenBufferSize(hOut, bufferSize);
}
// ===================================================================================================================================================
// ================================================================MAIN FUNCTION STARTED===============================================================================
// ===================================================================================================================================================
int main()
{
  setupConsole();

  ensureUserdataFolderExists();
  loadAdminCredentials();
  showLoadingBarColored();
  welcomeScreen();

  system("color F0");

  User currentUser = {"", ""};
  int mainChoice;

  do
  {
    system("cls");

    int centerX = 30, startY = 8; // Adjust X and Y values to center on your screen

    gotoXY(centerX, startY++);
    printf("========== MAIN MENU ==========");

    gotoXY(centerX, startY++);
    printf("1. Register");

    gotoXY(centerX, startY++);
    printf("2. Login");

    gotoXY(centerX, startY++);
    printf("3. Admin Login");

    gotoXY(centerX, startY++);
    printf("4. Exit");

    gotoXY(centerX, startY++);
    printf("==============================");

    gotoXY(centerX, startY++);
    printf("Enter your choice: ");
    gotoXY(centerX, startY++);
    scanf("%d", &mainChoice);
    switch (mainChoice)
    {
    case 1:
      gotoXY(centerX, startY++);
      registerUser();
      gotoXY(centerX, startY++);
      pressEnterToContinue();
      break;

    case 2:
      gotoXY(centerX, startY++);
      if (loginUser(&currentUser))
      {
        pressEnterToContinue();
        gotoXY(centerX, startY++);
        mainMenu(&currentUser);
        gotoXY(centerX, startY++);
      }
      else
      {
        gotoXY(centerX, startY++);
        pressEnterToContinue();
        gotoXY(centerX, startY++);
      }
      break;

    case 3:
    gotoXY(centerX, startY++);
      if (adminLogin())
      {
        printf("Admin login successful!\n");
        pressEnterToContinue();
        gotoXY(centerX, startY++);
        adminMenu();
      }
      else
      {
        printf("Invalid admin credentials.\n");
        pressEnterToContinue();
      }
      break;

    case 4:
         gotoXY(centerX, startY++);
      printf("Exiting Travel Planner. Goodbye Have A Nice Day!\n");
      break;

    default:
      printf("Invalid choice. Please try again.\n");
      pressEnterToContinue();
    }
  } while (mainChoice != 4);
  system("color 07");
  return 0;
}