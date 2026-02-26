import sqlite3

# Connect to the SQLite database
conn = sqlite3.connect('TriviaDB.sqlite')
cursor = conn.cursor()

# Prompt the user to input question details until they choose to stop
while True:
    # Prompt the user to input question details
    question = input("Enter the question (or type 'stop' to finish adding questions): ")
    
    if question.lower() == 'stop':
        break
    
    options = [input("Enter option 1: "),
               input("Enter option 2: "),
               input("Enter option 3: "),
               input("Enter option 4: ")]
    
    correct_answer = int(input("Enter the correct answer (1-4): "))

    # Validate correct_answer
    while correct_answer not in range(1, 5):
        print("Invalid input for correct answer. Please enter a number between 1 and 4.")
        correct_answer = int(input("Enter the correct answer (1-4): "))

    
    # Create a SQL query to insert the data into the Questions table
    sql_query = "INSERT INTO Questions (question, option1, option2, option3, option4, answer) VALUES (?, ?, ?, ?, ?, ?)"

    # Execute the query
    cursor.execute(sql_query, (question, options[0], options[1], options[2], options[3], correct_answer))
    
    print("Question added successfully!")

# Commit changes and close the connection
conn.commit()
conn.close()
