# gestion-des-etudiants-en-c
## ✨ Features

- Add a student manually or generate multiple students automatically.
- Add multiple students in one session.
- Display all students in a table format.
- Search for a student by ID.
- Modify student information.
- Delete one student, multiple students, or all students.
- Manage and update global configuration:
  - Number of modules
  - Module names
  - Coefficients
  - Class level
- Sort students by:
  - ID (ascending/descending)
  - Age (ascending/descending)
  - Average grade (ascending/descending)
  - Name (ascending/descending)
  - Surname (ascending/descending)
- Save and load data from CSV files:
  - `Global_info.csv`
  - `Etudion_info.csv`

---

## 📂 Project Structure

- **`Global_info.csv`** → Stores class configuration (modules, coefficients, number of students, etc.).
- **`Etudion_info.csv`** → Stores all students' information.
- **`main.c`** → Main program source code.

---

## 🛠️ Requirements

- A C compiler (GCC recommended)
- Standard C libraries (`stdio.h`, `stdlib.h`, `string.h`, `time.h`, `errno.h`, etc.)

---

## 🚀 Compilation & Execution

```bash
# Compile
gcc main.c -o student_manager

# Run
./student_manager
```

---

## 📖 Menu Options

When you run the program, you will be prompted with choices:

```
-1 → AUTO: Automatically generate N students
 0 → EXIT: Save & quit
 1 → Add one student
 2 → Add N students
 3 → Display all students
 4 → Search for student by ID
 5 → Delete student by ID
 6 → Delete N students by ID
 7 → Delete all students
 8 → Modify student by ID
 9 → Modify N students
10 → Modify global configuration
11 → Sort students
12 → Clear screen
```

---

## 🧮 Data Structures

- **`Etudiant_t`**
  - `id`
  - `nom` (name)
  - `pre_nom` (surname)
  - `age`
  - `niveau`
  - `notes` (array of floats)

- **`Global_info_t`**
  - `nb_Etudion` (number of students)
  - `nb_module` (number of modules)
  - `niveau_de_class` (class level)
  - `coifition` (array of coefficients)
  - `nom_module` (array of module names)

---

## 💾 Persistence

- Data is **automatically saved** when exiting.
- CSV files are human-readable and can be edited externally.

---

## ⚠️ Notes

- Max number of students: **100**
- Max number of modules: **20**
- Valid age range: **15–30**
- Valid grade range: **0.0–20.0**
- Student IDs must be **unique**.

---

## 📌 Future Improvements

- Add GPA ranking.
- Export data to formatted reports (TXT/PDF).
- Add graphical interface (GTK/Qt/SDL).
- Improve error handling and input validation.

---

## 👨‍💻 Author

Developed by **Salah Eddine Barri**  
2nd Year Computer Science Student (2AP)
