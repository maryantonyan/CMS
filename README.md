# 📇 Contact Management System (CMS)

A simple **C-based Contact Management System** built for practice and learning.  
It allows users to add, search, list, and remove contacts with details such as **name, phone, email, and notes**.  

---

## 🚀 Features
- Add new contacts  
- Search contacts by name  
- List all saved contacts  
- Remove contacts  
- Simple console-based UI  

---

## 🛠️ Technologies Used
- **C (Classic C, ISO C90/99 style)**  
- **Dynamic memory management** with `malloc` / `free`  
- **File handling**
- Built with **Visual Studio** (MSVC) but should also compile with GCC/Clang  

---

## 📦 Building the Project

### 🔹 Using Visual Studio
1. Open `CMS.sln` in **Visual Studio**.  
2. Select **Build > Build Solution** (`Ctrl + Shift + B`).  
3. Run the program from **Debug > Start Without Debugging** (`Ctrl + F5`).  

### 🔹 Using GCC (Linux / MinGW)
```bash
gcc -o cms main.c contact.c
./cms
````

---

## 📖 Usage

1. Run the program.
2. Choose an option from the menu:

   * **1. Add Contact** – enter name, phone, email, notes
   * **2. Delete Contact** – delete by index
   * **3. Search by Name** – search contact by name
   * **3. Search by Phone** – search contact by phone
   * **2. Update Contact** – update contact information
   * **4. List** – display all saved contacts
   * **4. Save to File** – dump the contacts into a file
   * **4. Load from File** – load the contacts from the file
   * **5. Exit** – quit the program

Example:

```
Enter your choice: 1
********** Adding a contact **********:
Enter contact name: Alice
Enter contact phone: 555-1234
Enter contact email: alice@example.com
Enter notes: Friend from school
```

---

## 📂 Project Structure

```
CMS/
│-- CMS.sln                # Visual Studio solution file
│-- CMS.vcxproj            # Project configuration
│-- include/               # Header files
│   ├── utils.h
│   └── contact.h
│-- src/                   # Source files
│   ├── main.c
│   ├── utils.c
│   └── contact.c
│-- build/                 # (ignored) compiled outputs
│-- README.md              # Project documentation
```

---

## 📜 License

This project is provided for learning purposes.