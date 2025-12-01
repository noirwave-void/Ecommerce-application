#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h> // Added for tolower()

// --- STRUCTURE DEFINITIONS ---

typedef struct {
    int id;
    char name[50];
    char category[30];
    float price;
    int stock;
} Product;

typedef struct {
    char username[30];
    char password[30];
    int isAdmin; // 1 for Admin, 0 for Regular User
} User;

typedef struct {
    char username[30];
    int productId;
    char productName[50];
    int quantity;
    float totalPrice;
    char date[20];
} Order;

typedef struct {
    int productId;
    int quantity;
} CartItem;

// --- GLOBAL VARIABLES ---
char *USER_FILE = "users.dat";
char *PROD_FILE = "products.dat";
char *ORDER_FILE = "orders.dat";
char *LOG_FILE = "log.txt";

User currentUser;
int isLoggedIn = 0;

// --- FUNCTION PROTOTYPES ---
void initFiles();
void logAction(char *action);
void registerUser();
int loginUser();
void adminMenu();
void userMenu();

// Admin Functions
void addProduct();
void displayProducts();
void deleteProduct();

// User Functions
void searchProduct();
void addToCart(CartItem **cart, int *cartSize);
void checkout(CartItem *cart, int cartSize);

// Helper for Case-Insensitive Search
void toLowerCase(char *str, char *dest);

// --- MAIN FUNCTION ---
int main() {
    initFiles();
    int choice;

    while (1) {
        printf("\n=== E-COMMERCE SYSTEM ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if (loginUser()) {
                    if (currentUser.isAdmin) {
                        logAction("Admin Logged In");
                        adminMenu();
                    } else {
                        logAction("User Logged In");
                        userMenu();
                    }
                }
                break;
            case 3:
                printf("Exiting system.\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}

// --- FILE HANDLING & UTILS ---

void initFiles() {
    FILE *fp;

    // 1. User File Initialization
    fp = fopen(USER_FILE, "rb");
    if (!fp) {
        fp = fopen(USER_FILE, "wb");
        User admin = {"admin", "admin123", 1};
        fwrite(&admin, sizeof(User), 1, fp);
        printf("Initialized users.dat with default Admin (admin/admin123)\n");
    }
    if(fp) fclose(fp);

    // 2. Product File Initialization (Auto-Populate if missing OR empty)
    fp = fopen(PROD_FILE, "rb");
    int shouldCreate = 0;

    if (!fp) {
        shouldCreate = 1; // File doesn't exist
    } else {
        // ROBUST CHECK: Try to read one product. 
        // If we can't read at least one valid item, the file is empty or corrupt.
        Product tempP;
        if (fread(&tempP, sizeof(Product), 1, fp) < 1) {
            shouldCreate = 1; 
        }
        fclose(fp);
    }

    if (shouldCreate) {
        fp = fopen(PROD_FILE, "wb"); // Create/Overwrite
        
        // Hardcoded list of 20 products as requested
        Product defaultProducts[] = {
            {3001, "Nike Air Force 1 '07 LV8", "Men's Lifestyle", 10795.00, 150},
            {3002, "Adidas Samba OG (Unisex)", "Originals/Casual", 10999.00, 230},
            {3003, "Nike Pegasus 41", "Men's Road Running", 11895.00, 95},
            {3004, "Adidas Ultraboost Light", "Women's Perf. Running", 18999.00, 85},
            {3005, "Nike Dunk Low Retro", "Lifestyle Sneaker", 8295.00, 180},
            {3006, "Adidas Stan Smith", "Originals/Casual", 8999.00, 200},
            {3007, "Nike Zoom Vomero 5 SE", "Max-Cushion Running", 15995.00, 70},
            {3008, "Adidas Campus 00s", "Originals/Skate Style", 10999.00, 140},
            {3009, "Nike Air Jordan 1 Low", "Men's Casual/Retro", 8295.00, 120},
            {3010, "Adidas Superstar II", "Originals/Classic", 11999.00, 160},
            {3011, "Nike Court Vision Low", "Men's Court Style", 6495.00, 250},
            {3012, "Adidas GrandCourt Alpha", "Sportswear/Casual", 8599.00, 190},
            {3013, "Nike Air Max Excee", "Men's Lifestyle", 8695.00, 110},
            {3014, "Adidas Forum Bold Stripes", "Women's Lifestyle", 10999.00, 75},
            {3015, "Nike Downshifter 13", "Budget Road Running", 4295.00, 320},
            {3016, "Adidas Lite Racer Adapt", "Men's Slip-On", 6999.00, 280},
            {3017, "Nike Air Jordan MVP 92", "Men's Basketball", 13295.00, 65},
            {3018, "Adidas Ultraboost 20", "Men's Running (Sale)", 6999.00, 90},
            {3019, "Nike Alphafly 3", "Men's Road Racing", 22795.00, 40},
            {3020, "Adidas AeroZoomXcel", "Unisex Budget Run", 5599.00, 135}
        };
        
        int count = sizeof(defaultProducts) / sizeof(defaultProducts[0]);
        if (fwrite(defaultProducts, sizeof(Product), count, fp) == count) {
            printf("Initialized products.dat with %d default items.\n", count);
        } else {
            printf("Error writing to products.dat!\n");
        }
        fclose(fp);
    }
}

void logAction(char *action) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) return;
    
    time_t t;
    time(&t);
    char *timeStr = ctime(&t);
    timeStr[strlen(timeStr)-1] = '\0';
    
    fprintf(fp, "[%s] User: %s - Action: %s\n", timeStr, 
            isLoggedIn ? currentUser.username : "Guest", action);
    fclose(fp);
}

// Helper function to convert string to lowercase for searching
void toLowerCase(char *str, char *dest) {
    int i = 0;
    while (str[i]) {
        dest[i] = tolower(str[i]);
        i++;
    }
    dest[i] = '\0';
}

// --- AUTHENTICATION ---

void registerUser() {
    User newUser;
    printf("\n--- Register ---\n");
    printf("Enter Username: ");
    scanf("%s", newUser.username);
    printf("Enter Password: ");
    scanf("%s", newUser.password);
    newUser.isAdmin = 0;

    FILE *fp = fopen(USER_FILE, "ab");
    fwrite(&newUser, sizeof(User), 1, fp);
    fclose(fp);
    
    printf("Registration Successful! Please Login.\n");
    logAction("New User Registered");
}

int loginUser() {
    char u[30], p[30];
    User temp;
    int found = 0;

    printf("\n--- Login ---\n");
    printf("Username: ");
    scanf("%s", u);
    printf("Password: ");
    scanf("%s", p);

    FILE *fp = fopen(USER_FILE, "rb");
    while (fread(&temp, sizeof(User), 1, fp)) {
        if (strcmp(temp.username, u) == 0 && strcmp(temp.password, p) == 0) {
            currentUser = temp;
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (found) {
        isLoggedIn = 1;
        printf("Login Successful! Welcome, %s.\n", currentUser.username);
        return 1;
    } else {
        printf("Invalid Credentials.\n");
        return 0;
    }
}

// --- ADMIN MODULE ---

void adminMenu() {
    int choice;
    while (1) {
        printf("\n--- ADMIN PANEL ---\n");
        printf("1. Add Product\n");
        printf("2. View All Products\n");
        printf("3. Delete Product\n");
        printf("4. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: deleteProduct(); break;
            case 4: isLoggedIn = 0; return;
        }
    }
}

void addProduct() {
    Product p;
    printf("Enter Product ID: ");
    scanf("%d", &p.id);
    // Use %[^\n] to allow spaces in name
    printf("Enter Name: ");
    scanf(" %[^\n]", p.name); 
    printf("Enter Category: ");
    scanf(" %[^\n]", p.category);
    printf("Enter Price: ");
    scanf("%f", &p.price);
    printf("Enter Stock: ");
    scanf("%d", &p.stock);

    FILE *fp = fopen(PROD_FILE, "ab");
    fwrite(&p, sizeof(Product), 1, fp);
    fclose(fp);
    printf("Product Added.\n");
    logAction("Admin added product");
}

void displayProducts() {
    Product p;
    FILE *fp = fopen(PROD_FILE, "rb");
    if(!fp) { printf("No products found.\n"); return; }
    
    printf("\n%-6s %-30s %-25s %-10s %-5s\n", "ID", "Name", "Category", "Price", "Stock");
    printf("--------------------------------------------------------------------------------\n");
    while(fread(&p, sizeof(Product), 1, fp)) {
        printf("%-6d %-30s %-25s %-10.2f %-5d\n", p.id, p.name, p.category, p.price, p.stock);
    }
    fclose(fp);
}

void deleteProduct() {
    int targetId, found = 0, count = 0;
    printf("Enter Product ID to delete: ");
    scanf("%d", &targetId);

    FILE *fp = fopen(PROD_FILE, "rb");
    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    int totalProducts = fileSize / sizeof(Product);
    Product *pArray = (Product *)malloc(totalProducts * sizeof(Product));
    fread(pArray, sizeof(Product), totalProducts, fp);
    fclose(fp);

    for (int i = 0; i < totalProducts; i++) {
        if (pArray[i].id == targetId) {
            found = 1;
            for (int j = i; j < totalProducts - 1; j++) {
                pArray[j] = pArray[j+1];
            }
            totalProducts--;
            break; 
        }
    }

    if (found) {
        fp = fopen(PROD_FILE, "wb");
        fwrite(pArray, sizeof(Product), totalProducts, fp);
        fclose(fp);
        printf("Product Deleted Successfully.\n");
        logAction("Admin deleted product");
    } else {
        printf("Product ID not found.\n");
    }

    free(pArray);
}

// --- USER MODULE ---

void userMenu() {
    int choice;
    CartItem *cart = NULL;
    int cartSize = 0;

    while (1) {
        printf("\n--- USER PANEL ---\n");
        printf("1. Browse Products\n");
        printf("2. Search Product\n");
        printf("3. Add to Cart\n");
        printf("4. Checkout & Bill\n");
        printf("5. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: displayProducts(); break;
            case 2: searchProduct(); break;
            case 3: addToCart(&cart, &cartSize); break;
            case 4: checkout(cart, cartSize); 
                    if(cart) free(cart);
                    cart = NULL;
                    cartSize = 0;
                    break;
            case 5: 
                isLoggedIn = 0; 
                if(cart) free(cart);
                return;
        }
    }
}

// UPDATED: Relative & Case-Insensitive Search
void searchProduct() {
    char query[50];
    char lowerQuery[50];
    char lowerName[50];
    char lowerCat[50];
    Product p;
    int found = 0;
    
    printf("Enter Product Name or Category to search: ");
    scanf("%s", query);
    
    // Convert query to lowercase
    toLowerCase(query, lowerQuery);

    FILE *fp = fopen(PROD_FILE, "rb");
    printf("\n%-6s %-30s %-10s\n", "ID", "Name", "Price");
    printf("------------------------------------------------\n");
    
    while(fread(&p, sizeof(Product), 1, fp)) {
        // Convert product data to lowercase for comparison
        toLowerCase(p.name, lowerName);
        toLowerCase(p.category, lowerCat);

        // strstr checks if lowerQuery is inside lowerName (Substring match)
        // This handles "First few letters" logic too (e.g. "nik" finds "nike")
        if (strstr(lowerName, lowerQuery) != NULL || strstr(lowerCat, lowerQuery) != NULL) {
            printf("%-6d %-30s %-10.2f\n", p.id, p.name, p.price);
            found = 1;
        }
    }
    if (!found) printf("No matching products found.\n");
    fclose(fp);
}

void addToCart(CartItem **cart, int *cartSize) {
    int pid, qty;
    printf("Enter Product ID to buy: ");
    scanf("%d", &pid);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    FILE *fp = fopen(PROD_FILE, "rb");
    Product p;
    int exists = 0;
    while(fread(&p, sizeof(Product), 1, fp)) {
        if(p.id == pid) {
            if(p.stock >= qty) exists = 1;
            else printf("Insufficient Stock (Available: %d)\n", p.stock);
            break;
        }
    }
    fclose(fp);

    if(exists) {
        (*cartSize)++;
        *cart = (CartItem *)realloc(*cart, (*cartSize) * sizeof(CartItem));
        
        (*cart)[(*cartSize)-1].productId = pid;
        (*cart)[(*cartSize)-1].quantity = qty;
        
        printf("Item added to cart.\n");
    }
}

void checkout(CartItem *cart, int cartSize) {
    if (cartSize == 0) {
        printf("Cart is empty.\n");
        return;
    }

    float grandTotal = 0;
    FILE *fpProd = fopen(PROD_FILE, "rb+");
    FILE *fpOrder = fopen(ORDER_FILE, "ab");

    printf("\n--- BILL RECEIPT ---\n");
    printf("User: %s\n", currentUser.username);
    printf("%-30s %-5s %-10s %-10s\n", "Item", "Qty", "Price", "Total");

    for (int i = 0; i < cartSize; i++) {
        Product p;
        rewind(fpProd); 
        
        while(fread(&p, sizeof(Product), 1, fpProd)) {
            if (p.id == cart[i].productId) {
                float total = p.price * cart[i].quantity;
                grandTotal += total;
                
                printf("%-30s %-5d %-10.2f %-10.2f\n", p.name, cart[i].quantity, p.price, total);

                p.stock -= cart[i].quantity;
                fseek(fpProd, -sizeof(Product), SEEK_CUR);
                fwrite(&p, sizeof(Product), 1, fpProd);

                Order newOrder;
                strcpy(newOrder.username, currentUser.username);
                newOrder.productId = p.id;
                strcpy(newOrder.productName, p.name);
                newOrder.quantity = cart[i].quantity;
                newOrder.totalPrice = total;
                
                time_t t = time(NULL);
                struct tm *tm = localtime(&t);
                strftime(newOrder.date, 20, "%Y-%m-%d", tm);
                
                fwrite(&newOrder, sizeof(Order), 1, fpOrder);
                break;
            }
        }
    }
    printf("------------------------------------------------------\n");
    printf("Grand Total: %.2f\n", grandTotal);
    
    fclose(fpProd);
    fclose(fpOrder);
    logAction("User Checkout Completed");
}