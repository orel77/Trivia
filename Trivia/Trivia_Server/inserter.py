import sqlite3

# List of questions and their options along with the correct answer index
questions = [
    ("What color is a banana?", "Red", "Blue", "Yellow", "Purple", 3),
    ("What is the capital of France?", "Rome", "Berlin", "Paris", "Madrid", 3),
    ("How many legs does a spider have?", "4", "6", "8", "10", 3),
    ("What planet do we live on?", "Mars", "Earth", "Jupiter", "Venus", 2),
    ("Which animal barks?", "Cat", "Dog", "Cow", "Bird", 2),
    ("What is H2O commonly known as?", "Oxygen", "Salt", "Water", "Hydrogen", 3),
    ("What is 2 + 2?", "3", "4", "5", "6", 2),
    ("Which fruit is typically red?", "Banana", "Apple", "Lemon", "Orange", 2),
    ("What do cows produce?", "Water", "Milk", "Soda", "Juice", 2),
    ("What is the opposite of hot?", "Warm", "Cold", "Boiling", "Lukewarm", 2),
    ("How many continents are there on Earth?", "5", "6", "7", "8", 3),
    ("Which is not a fruit?", "Carrot", "Apple", "Banana", "Orange", 1),
    ("What shape is a basketball?", "Square", "Triangle", "Circle", "Sphere", 4),
    ("What color is the sky during a clear day?", "Green", "Blue", "Red", "Yellow", 2),
    ("Which animal is known as man's best friend?", "Cat", "Dog", "Parrot", "Fish", 2),
    ("What do you call a baby dog?", "Kitten", "Cub", "Puppy", "Calf", 3),
    ("What is 10 - 3?", "5", "6", "7", "8", 3),
    ("What is the primary language spoken in Spain?", "English", "French", "Spanish", "German", 3),
    ("What is the largest planet in our solar system?", "Earth", "Mars", "Jupiter", "Venus", 3),
    ("What is the chemical symbol for gold?", "Au", "Ag", "Fe", "Hg", 1),
    ("Which season comes after winter?", "Summer", "Spring", "Autumn", "Monsoon", 2),
    ("What color are zebras?", "Black and white", "Brown and white", "Red and white", "Green and white", 1),
    ("How many days are in a week?", "5", "6", "7", "8", 3),
    ("What is the boiling point of water in Celsius?", "50", "75", "100", "150", 3),
    ("Which bird is known for its colorful feathers?", "Penguin", "Crow", "Peacock", "Sparrow", 3),
    ("How many hours are there in a day?", "12", "24", "36", "48", 2),
    ("Which vegetable is orange?", "Tomato", "Potato", "Carrot", "Cucumber", 3),
    ("What is 5 x 5?", "20", "25", "30", "35", 2),
    ("What is the main ingredient in bread?", "Sugar", "Salt", "Flour", "Butter", 3),
    ("What is the currency of the United States?", "Euro", "Pound", "Dollar", "Yen", 3),
    ("What animal is known for building dams?", "Beaver", "Bear", "Rabbit", "Deer", 1),
    ("What is the color of an emerald?", "Blue", "Red", "Green", "Yellow", 3),
    ("What is the smallest unit of matter?", "Molecule", "Atom", "Cell", "Electron", 2),
    ("Which planet is known as the Red Planet?", "Mercury", "Venus", "Mars", "Saturn", 3),
    ("How many fingers are on a human hand?", "3", "4", "5", "6", 3),
    ("Which country is famous for the Eiffel Tower?", "Italy", "Spain", "France", "Germany", 3),
    ("What is the process by which plants make food?", "Photosynthesis", "Metabolism", "Respiration", "Digestion", 1),
    ("What is 20 / 4?", "3", "4", "5", "6", 3),
    ("What is the primary gas in Earth's atmosphere?", "Oxygen", "Carbon Dioxide", "Nitrogen", "Hydrogen", 3),
    ("Which sea creature has eight legs?", "Fish", "Crab", "Octopus", "Shark", 3),
    ("Which month has 28 or 29 days?", "January", "February", "March", "April", 2),
    ("What color is a school bus usually?", "Red", "Blue", "Yellow", "Green", 3),
    ("What do bees produce?", "Milk", "Silk", "Honey", "Wax", 3),
    ("What is the largest mammal?", "Elephant", "Whale", "Shark", "Hippopotamus", 2),
    ("Which instrument has 88 keys?", "Violin", "Guitar", "Piano", "Flute", 3),
    ("What shape is a stop sign?", "Triangle", "Circle", "Hexagon", "Octagon", 4),
    ("What is the top color of a rainbow?", "Blue", "Red", "Green", "Yellow", 2),
    ("Which organ pumps blood through the body?", "Brain", "Liver", "Heart", "Kidney", 3),
    ("What is the main ingredient in a salad?", "Lettuce", "Bread", "Rice", "Pasta", 1),
    ("How many wheels does a tricycle have?", "2", "3", "4", "5", 2),
    ("What does a thermometer measure?", "Weight", "Distance", "Temperature", "Speed", 3),
    ("What is the capital of Japan?", "Beijing", "Seoul", "Tokyo", "Bangkok", 3),
    ("Which animal is known for its long neck?", "Lion", "Elephant", "Giraffe", "Kangaroo", 3),
    ("What is the chemical symbol for oxygen?", "O", "O2", "Ox", "Oy", 1)
]

# Connect to the SQLite database
conn = sqlite3.connect('TriviaDB.sqlite')
cursor = conn.cursor()

# Insert each question into the database
for question in questions:
    cursor.execute('''
        INSERT INTO Questions (question, option1, option2, option3, option4, answer)
        VALUES (?, ?, ?, ?, ?, ?)
    ''', question)

# Commit the transaction and close the connection
conn.commit()
conn.close()
