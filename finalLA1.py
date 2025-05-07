class HashTable:
    def __init__(self):
        self.size = int(input("Table size: "))
        self.table = [-1] * self.size

    def insert(self, num):
        index = num % self.size
        if self.table[index] == -1:
            self.table[index] = num
            print(f"{num} added at {index}")
        else:
            print(f"Collision at {index}")
            print("1. Linear Probing\n2. Quadratic Probing")
            choice = int(input("Choose: "))0
            if choice == 1:
                self.linear(num)
            elif choice == 2:
                self.quadratic(num)
            else:
                print("Wrong choice!")

    def linear(self, num):
        i = 1
        while i < self.size:
            index = (num + i) % self.size
            if self.table[index] == -1:
                self.table[index] = num
                print(f"{num} added at {index} (Linear)")
                return
            i += 1
        print("Table full")

    def quadratic(self, num):
        i = 1
        while i < self.size:
            index = (num + i*i) % self.size
            if self.table[index] == -1:
                self.table[index] = num
                print(f"{num} added at {index} (Quadratic)")
                return
            i += 1
        print("Table full")

    def search(self, num):
        i = 0
        count = 1
        while i < self.size:
            index = (num + i) % self.size
            if self.table[index] == num:
                print(f"Found at {index} in {count} steps")
                return
            elif self.table[index] == -1:
                break
            i += 1
            count += 1
        print("Not found")

    def display(self):
        print("\nIndex\tNumber")
        for i in range(self.size):
            print(f"{i}\t{self.table[i]}")

# Main
ht = HashTable()
while True:
    print("\n1. Insert\n2. Display\n3. Search\n4. Exit")
    ch = int(input("Choice: "))
    if ch == 1:
        n = int(input("Enter number: "))
        ht.insert(n)
    elif ch == 2:
        ht.display()
    elif ch == 3:
        n = int(input("Search number: "))
        ht.search(n)
    elif ch == 4:
        break
    else:
        print("Invalid")
