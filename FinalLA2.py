class Node:
    def __init__(self, key, value):
        self.key = key
        self.value = value
        self.next = None  # For chaining (linked list)


class HashTable:
    def __init__(self, size=10):
        self.size = size
        self.table = [None] * size  # Initialize hash table with empty slots

    def _hash(self, key):
        """Hash function to calculate index."""
        return key % self.size

    def insert(self, key, value):
        index = self._hash(key)

        # Check for duplicate key
        if self.find(key) is not None:
            print(f"❌ Error: Duplicate key '{key}' not allowed.")
            return

        new_node = Node(key, value)

        if self.table[index] is None:
            self.table[index] = new_node
        else:
            # Chaining: add to the end of the list
            current = self.table[index]
            while current.next:
                current = current.next
            current.next = new_node
        print(f"✅ Inserted ({key}, {value}) at index {index}")

    def find(self, key):
        index = self._hash(key)
        current = self.table[index]

        while current:
            if current.key == key:
                return current.value
            current = current.next
        return None

    def delete(self, key):
        index = self._hash(key)
        current = self.table[index]
        previous = None

        while current:
            if current.key == key:
                if previous:
                    previous.next = current.next
                else:
                    self.table[index] = current.next
                print(f"✅ Key {key} deleted.")
                return
            previous = current
            current = current.next

        print(f"❌ Error: Key {key} not found.")

    def display(self):
        print("\n📦 Hash Table Contents:")
        for i in range(self.size):
            print(f"[{i}] -> ", end="")
            current = self.table[i]
            while current:
                print(f"({current.key}, {current.value}) -> ", end="")
                current = current.next
            print("None")


if __name__ == "__main__":
    ht = HashTable()

    ht.insert(1, "Apple")
    ht.insert(11, "Banana")  # This will cause a collision with key 1
    ht.insert(2, "Cherry")

    ht.display()

    print("\n🔍 Find 11:", ht.find(11))  # Output: Banana
    print("🔍 Find 5:", ht.find(5))     # Output: None

    ht.delete(11)
    ht.display()

    ht.delete(5)  # Trying to delete a key that doesn't exist
