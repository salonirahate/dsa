class Data:
    """Data object to hold the key, value, and chain for collision handling"""
    def __init__(self, key, value):
        self.key = key
        self.value = value
        self.chain = -1  # -1 indicates no chain (no collision)


class Hashing:
    def __init__(self):
        self.M = int(input("Enter Size of the Table: "))  # Size of the hash table
        self.table = [Data(-1, -1)] * self.M  # Initialize table with empty data objects

    def display(self):
        """Display the current state of the table"""
        print("INDEX\tKEY\tVALUE\tCHAIN")
        for i in range(self.M):
            print(f"{i}\t{self.table[i].key}\t{self.table[i].value}\t{self.table[i].chain}")

    def insert(self, key, value):
        """Insert a key-value pair into the table, handling collisions with linear probing"""
        index = key % self.M  # Hash function to get the index
        if self.table[index].key == -1:  # If the slot is empty, insert directly
            self.table[index] = Data(key, value)
            print(f"Key {key} inserted at index {index}")
        else:  # Collision occurred, use linear probing to resolve it
            for i in range(1, self.M):
                new_index = (index + i) % self.M  # Linear probing
                if self.table[new_index].key == -1:  # Empty slot found
                    self.table[new_index] = Data(key, value)
                    # Set chain if necessary
                    for j in range(self.M):
                        if self.table[j].key % self.M == key % self.M and self.table[j].chain == -1:
                            self.table[j].chain = new_index
                            break
                    print(f"Key {key} inserted at index {new_index}")
                    return
            print("Insertion failed. Table is full.")

    def search(self, key):
        """Search for a key in the table"""
        index = key % self.M  # Find initial index using the hash function
        for i in range(self.M):
            new_index = (index + i) % self.M  # Linear probing search
            if self.table[new_index].key == key:
                print(f"Key {key} found at index {new_index} with value {self.table[new_index].value}")
                return
            elif self.table[new_index].chain != -1:  # Check if there’s a chain
                while self.table[new_index].chain != -1:
                    if self.table[self.table[new_index].chain].key == key:
                        print(f"Key {key} found with chaining at index {new_index}")
                        print(f"Value = {self.table[new_index].value}")
                        return
                    new_index = self.table[new_index].chain  # Move to the next chained index
        print("Key not found.")

    def delete(self, key):
        """Delete a key-value pair from the table"""
        index = key % self.M
        for i in range(self.M):
            new_index = (index + i) % self.M  # Linear probing to find the key
            if self.table[new_index].key == key:
                # Mark the slot as empty
                self.table[new_index] = Data(-1, -1)
                # Fix any chaining references
                chain_val = self.table[new_index].chain
                self.table[new_index].chain = -1
                for j in range(self.M):
                    if self.table[j].chain == new_index:
                        self.table[j].chain = chain_val
                        print(f"Key {key} deleted from index {new_index}")
                        return
        print(f"Key {key} not found for deletion.")

# Main Program
def main():
    h = Hashing()

    while True:
        print("\nMENU:")
        print("1) Insert Data")
        print("2) Display Table")
        print("3) Search Record")
        print("4) Delete Key")
        print("5) Exit")
        
        choice = int(input("Enter your choice: "))
        
        if choice == 1:
            key = int(input("Enter Key: "))
            value = input("Enter Value: ")
            h.insert(key, value)
            h.display()
        
        elif choice == 2:
            h.display()
        
        elif choice == 3:
            key = int(input("Enter Key to Search: "))
            h.search(key)
        
        elif choice == 4:
            key = int(input("Enter Key to Delete: "))
            h.delete(key)
        
        elif choice == 5:
            print("Exiting the program.")
            break
        
        else:
            print("Invalid choice, please try again.")

if __name__ == "__main__":
    main()
