class Data:  # Data object with key, value, and chain for handling collisions
    def __init__(self, key, value):
        self.key = key
        self.value = value
        self.chain = -1  # -1 indicates no chain

class HashTable:
    def __init__(self):
        self.M = int(input("Enter size of the hash table: "))  # Size of the table
        self.table = [Data(-1, -1)] * self.M  # Initialize table with empty data objects
    
    def display(self):
        print("Index\tKey\tValue\tChain")
        for i in range(self.M):
            print(f"{i}\t{self.table[i].key}\t{self.table[i].value}\t{self.table[i].chain}")
    
    def insert(self, key, value):
        index = key % self.M  # Hash function to find index
        
        if self.table[index].key == -1:  # No collision
            self.table[index] = Data(key, value)
            print(f"{key} inserted at index {index}")
        else:  # Collision occurred, use linear probing
            for i in range(1, self.M):
                new_index = (index + i) % self.M
                if self.table[new_index].key == -1:  # Empty slot found
                    self.table[new_index] = Data(key, value)
                    print(f"{key} inserted at index {new_index}")
                    break
            else:
                print("Failed to insert record. Table is full.")
    
    def search(self, key):
        index = key % self.M  # Find index using hash function
        for i in range(self.M):
            new_index = (index + i) % self.M
            if self.table[new_index].key == key:
                print(f"Key {key} found at index {new_index} with value {self.table[new_index].value}")
                return new_index
            if self.table[new_index].key == -1:
                print(f"Key {key} not found.")
                return -1
        print(f"Key {key} not found.")
        return -1
    
    def delete(self, key):
        index = self.search(key)  # Search for the key
        if index != -1:
            self.table[index].key = -1  # Mark as deleted
            self.table[index].value = -1
            self.table[index].chain = -1
            print(f"Key {key} deleted.")
        else:
            print(f"Key {key} not found to delete.")

# Main Program
def main():
    hash_table = HashTable()
    
    while True:
        print("\nMENU:")
        print("1) Insert Data")
        print("2) Display Records")
        print("3) Search Record")
        print("4) Delete Key")
        print("5) Exit")
        
        choice = int(input("Enter your choice: "))
        
        if choice == 1:
            key = int(input("Enter key: "))
            value = input("Enter value: ")
            hash_table.insert(key, value)
            hash_table.display()
        
        elif choice == 2:
            hash_table.display()
        
        elif choice == 3:
            key = int(input("Enter key to search: "))
            hash_table.search(key)
        
        elif choice == 4:
            key = int(input("Enter key to delete: "))
            hash_table.delete(key)
        
        elif choice == 5:
            print("Exiting program...")
            break  # Exit the program
        
        else:
            print("Invalid choice. Please try again.")

if __name__ == "__main__":
    main()
