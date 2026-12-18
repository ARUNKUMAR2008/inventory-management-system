/*
 * INVENTORY MANAGEMENT SYSTEM
 * Course: Problem Solving and Programming in C
 *
 * Features:
 * 1. Add, display, search, update and delete products
 * 2. Stock In and Stock Out with bill calculation
 * 3. Low-stock report (quantity <= 10)
 * 4. Inventory summary
 * 5. Permanent storage in inventory.dat
 *
 * Compile: gcc inventory_management.c -o inventory
 * Run:     ./inventory       (Windows: inventory.exe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "inventory.dat"
#define NAME_LENGTH 50
#define LOW_STOCK_LIMIT 10

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int quantity;
    float price;
} Product;

void clear_input_buffer(void);
int read_int(const char *prompt);
float read_float(const char *prompt);
void read_text(const char *prompt, char *text, int size);
int load_products(Product products[]);
void save_products(Product products[], int count);
int find_product(Product products[], int count, int id);
void add_product(Product products[], int *count);
void display_products(Product products[], int count);
void search_product(Product products[], int count);
void update_product(Product products[], int count);
void delete_product(Product products[], int *count);
void stock_in(Product products[], int count);
void stock_out(Product products[], int count);
void low_stock_report(Product products[], int count);
void inventory_summary(Product products[], int count);

int main(void) {
    Product products[1000];
    int count = load_products(products);
    int choice;

    printf("\n========================================\n");
    printf("       INVENTORY MANAGEMENT SYSTEM\n");
    printf("========================================\n");

    do {
        printf("\n--------------- MAIN MENU --------------\n");
        printf("1. Add Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Stock In\n");
        printf("7. Stock Out\n");
        printf("8. Low-Stock Report\n");
        printf("9. Inventory Summary\n");
        printf("0. Save and Exit\n");
        printf("----------------------------------------\n");

        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1: add_product(products, &count); break;
            case 2: display_products(products, count); break;
            case 3: search_product(products, count); break;
            case 4: update_product(products, count); break;
            case 5: delete_product(products, &count); break;
            case 6: stock_in(products, count); break;
            case 7: stock_out(products, count); break;
            case 8: low_stock_report(products, count); break;
            case 9: inventory_summary(products, count); break;
            case 0:
                save_products(products, count);
                printf("\nData saved successfully. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select 0 to 9.\n");
        }
    } while (choice != 0);

    return 0;
}

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard extra input */
    }
}

int read_int(const char *prompt) {
    int value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        clear_input_buffer();

        if (result == 1)
            return value;

        printf("Invalid input. Please enter a whole number.\n");
    }
}

float read_float(const char *prompt) {
    float value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &value);
        clear_input_buffer();

        if (result == 1 && value >= 0)
            return value;

        printf("Invalid input. Please enter a non-negative number.\n");
    }
}

void read_text(const char *prompt, char *text, int size) {
    size_t length;

    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }

    length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else {
        clear_input_buffer();
    }
}

int load_products(Product products[]) {
    FILE *file = fopen(FILE_NAME, "rb");
    int count = 0;

    if (file == NULL)
        return 0;

    while (count < 1000 &&
           fread(&products[count], sizeof(Product), 1, file) == 1) {
        count++;
    }

    fclose(file);
    return count;
}

void save_products(Product products[], int count) {
    FILE *file = fopen(FILE_NAME, "wb");

    if (file == NULL) {
        printf("Error: Could not save inventory data.\n");
        return;
    }

    if (count > 0)
        fwrite(products, sizeof(Product), count, file);

    fclose(file);
}

int find_product(Product products[], int count, int id) {
    int i;

    for (i = 0; i < count; i++) {
        if (products[i].id == id)
            return i;
    }

    return -1;
}

void add_product(Product products[], int *count) {
    int i;
    int new_id = 101;

    if (*count >= 1000) {
        printf("Inventory is full. Cannot add more products.\n");
        return;
    }

    for (i = 0; i < *count; i++) {
        if (products[i].id >= new_id)
            new_id = products[i].id + 1;
    }

    products[*count].id = new_id;
    read_text("Enter product name: ", products[*count].name, NAME_LENGTH);

    if (strlen(products[*count].name) == 0) {
        printf("Product name cannot be empty. Product not added.\n");
        return;
    }

    products[*count].quantity = read_int("Enter quantity: ");
    while (products[*count].quantity < 0) {
        printf("Quantity cannot be negative.\n");
        products[*count].quantity = read_int("Enter quantity: ");
    }

    products[*count].price = read_float("Enter price per unit: ");

    printf("Product added successfully. Product ID: %d\n", new_id);
    (*count)++;
    save_products(products, *count);
}

void display_products(Product products[], int count) {
    int i;

    if (count == 0) {
        printf("\nNo products available.\n");
        return;
    }

    printf("\n%-8s %-25s %-12s %-12s %s\n",
           "ID", "Product Name", "Quantity", "Price", "Status");
    printf("---------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-8d %-25s %-12d Rs.%-9.2f %s\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price,
               products[i].quantity <= LOW_STOCK_LIMIT ? "LOW STOCK" : "OK");
    }
}

void search_product(Product products[], int count) {
    int id = read_int("Enter product ID to search: ");
    int index = find_product(products, count, id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("\nProduct found:\n");
    printf("ID       : %d\n", products[index].id);
    printf("Name     : %s\n", products[index].name);
    printf("Quantity : %d\n", products[index].quantity);
    printf("Price    : Rs. %.2f\n", products[index].price);
}

void update_product(Product products[], int count) {
    int id = read_int("Enter product ID to update: ");
    int index = find_product(products, count, id);
    char new_name[NAME_LENGTH];
    int new_quantity;

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    read_text("Enter new product name: ", new_name, NAME_LENGTH);
    if (strlen(new_name) > 0)
        strcpy(products[index].name, new_name);

    new_quantity = read_int("Enter new quantity: ");
    while (new_quantity < 0) {
        printf("Quantity cannot be negative.\n");
        new_quantity = read_int("Enter new quantity: ");
    }

    products[index].quantity = new_quantity;
    products[index].price = read_float("Enter new price per unit: ");

    save_products(products, count);
    printf("Product updated successfully.\n");
}

void delete_product(Product products[], int *count) {
    int id = read_int("Enter product ID to delete: ");
    int index = find_product(products, *count, id);
    int i;

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    for (i = index; i < *count - 1; i++)
        products[i] = products[i + 1];

    (*count)--;
    save_products(products, *count);
    printf("Product deleted successfully.\n");
}

void stock_in(Product products[], int count) {
    int id = read_int("Enter product ID: ");
    int index = find_product(products, count, id);
    int quantity;

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("Product: %s | Current stock: %d\n",
           products[index].name, products[index].quantity);

    quantity = read_int("Enter quantity to add: ");
    if (quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    products[index].quantity += quantity;
    save_products(products, count);

    printf("Stock updated. New quantity: %d\n",
           products[index].quantity);
}

void stock_out(Product products[], int count) {
    int id = read_int("Enter product ID: ");
    int index = find_product(products, count, id);
    int quantity;
    float bill;

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("Product: %s | Available stock: %d\n",
           products[index].name, products[index].quantity);

    quantity = read_int("Enter quantity to sell: ");
    if (quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    if (quantity > products[index].quantity) {
        printf("Not enough stock. Transaction cancelled.\n");
        return;
    }

    products[index].quantity -= quantity;
    bill = quantity * products[index].price;

    save_products(products, count);

    printf("\nStock out successful.\n");
    printf("Bill amount: Rs. %.2f\n", bill);

    if (products[index].quantity <= LOW_STOCK_LIMIT)
        printf("ALERT: Low stock! Remaining quantity: %d\n",
               products[index].quantity);
}

void low_stock_report(Product products[], int count) {
    int i;
    int found = 0;

    printf("\n--------------- LOW-STOCK REPORT ---------------\n");
    printf("Products with quantity %d or less:\n", LOW_STOCK_LIMIT);

    for (i = 0; i < count; i++) {
        if (products[i].quantity <= LOW_STOCK_LIMIT) {
            printf("ID: %d | Name: %-20s | Quantity: %d\n",
                   products[i].id,
                   products[i].name,
                   products[i].quantity);
            found = 1;
        }
    }

    if (!found)
        printf("No low-stock products.\n");
}

void inventory_summary(Product products[], int count) {
    int i;
    int total_units = 0;
    float total_value = 0.0f;

    for (i = 0; i < count; i++) {
        total_units += products[i].quantity;
        total_value += products[i].quantity * products[i].price;
    }

    printf("\n------------- INVENTORY SUMMARY -------------\n");
    printf("Total number of products : %d\n", count);
    printf("Total units in stock      : %d\n", total_units);
    printf("Total inventory value     : Rs. %.2f\n", total_value);
}
