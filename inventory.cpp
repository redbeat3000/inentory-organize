#include <string>
#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>

// ============================================================================
//  Item
// ============================================================================
class Item {
private:
    std::string name;
    int         quantity;
    float       price;

public:
    Item(std::string name, int quantity, float price)
        : name{std::move(name)}, quantity{quantity}, price{price} {}

    std::string get_name()     const { return name; }
    int         get_quantity() const { return quantity; }
    float       get_price()    const { return price; }

    void set_quantity(int new_quantity) { quantity = new_quantity; }

    bool is_match(const std::string& other) const { return name == other; }
};

// ============================================================================
//  Inventory
//  Uses std::vector<Item> instead of a C-style array.
//
//  Benefits over a fixed-size array:
//    - Dynamic sizing: grows/shrinks automatically — no MAX_ITEMS cap.
//    - remove_item() can fully erase zero-quantity items with a single
//      erase() call rather than manually shifting elements.
//    - Range-based for loops, std::find_if, and other STL algorithms work
//      directly on the container without index arithmetic.
//    - No risk of out-of-bounds writes when the inventory is full.
// ============================================================================
class Inventory {
private:
    std::vector<Item> items;

    // Returns an iterator to the first item whose name matches, or end().
    std::vector<Item>::iterator find_item(const std::string& name) {
        return std::find_if(items.begin(), items.end(),
                            [&name](const Item& item) {
                                return item.is_match(name);
                            });
    }

public:
    // Add an item to the inventory.
    // If an item with the same name already exists, increase its quantity.
    void add_item(const std::string& name, int quantity, float price) {
        auto it = find_item(name);
        if (it != items.end()) {
            it->set_quantity(it->get_quantity() + quantity);
        } else {
            items.emplace_back(name, quantity, price);
        }
    }

    // Remove 'quantity' units of the named item.
    //
    // FIX: previously the function only decremented quantity and left
    // zero-quantity items in the container. Now, if the quantity reaches
    // zero (or would go negative), the item is fully erased from the vector.
    void remove_item(const std::string& name, int quantity) {
        auto it = find_item(name);
        if (it == items.end()) {
            std::cout << "Item \"" << name << "\" not found in inventory.\n";
            return;
        }

        int new_quantity = it->get_quantity() - quantity;

        if (new_quantity <= 0) {
            // Completely erase the item — no ghost zero-quantity entries left.
            items.erase(it);
            std::cout << "\"" << name << "\" removed from inventory.\n";
        } else {
            it->set_quantity(new_quantity);
            std::cout << "\"" << name << "\" quantity updated to "
                      << new_quantity << ".\n";
        }
    }

    // Print every item currently in the inventory.
    void print_inventory() const {
        if (items.empty()) {
            std::cout << "Inventory is empty.\n";
            return;
        }
        std::cout << "\n--- Inventory (" << items.size() << " item(s)) ---\n";
        for (const auto& item : items) {
            std::cout << "  " << item.get_name()
                      << "  qty: " << item.get_quantity()
                      << "  price: $" << item.get_price() << "\n";
        }
        std::cout << "-------------------------------\n";
    }

    // Return the number of distinct item types currently held.
    int item_count() const {
        return static_cast<int>(items.size());
    }
};

// ============================================================================
//  Main — exercise the inventory system
// ============================================================================
int main() {
    Inventory inv;

    // Add items
    inv.add_item("Health Potion",  5, 9.99f);
    inv.add_item("Shield",         2, 49.99f);
    inv.add_item("Sword",          1, 149.99f);
    inv.add_item("Health Potion",  3, 9.99f);   // should stack → qty 8
    inv.print_inventory();

    // Remove some quantity — item should remain
    inv.remove_item("Health Potion", 4);
    inv.print_inventory();

    // Remove remaining quantity — item should be fully erased
    inv.remove_item("Health Potion", 4);
    inv.print_inventory();

    // Attempt to remove a non-existent item
    inv.remove_item("Helmet", 1);

    // Remove all of one item in a single call
    inv.remove_item("Shield", 2);
    inv.print_inventory();

    return 0;
}
