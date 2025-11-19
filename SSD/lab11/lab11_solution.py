
def scramble_string(s):
    a = ""
    b = ""
    if len(s)%2 == 0 :
        a = s[:len(s)//2]
        b = s[len(s)//2:]
    else :
        a = s[:(len(s)//2 + 1)]
        b = s[(len(s)//2 + 1):]
    return a + "".join(reversed(b))

def sort_courses(course_list):
    return sorted(course_list, key=lambda x : x[1], reverse=True)


def setops(robotics_club, ai_club):
    r1 = set(robotics_club)
    a1 = set(ai_club)
    I1 = sorted(list(r1 & a1))
    U1 = sorted(list(r1 | a1))
    D1 = sorted(list(r1 - a1))
    return I1, U1, D1

def create_dict(robotics_club, ai_club):
    students_club = {}
    for student in robotics_club:
        students_club.setdefault(student.strip(), []).append("robotics_club")
    for student in ai_club:
        students_club.setdefault(student.strip(), []).append("ai_club")
    for student in students_club:
        students_club[student].sort()
   
    return dict(sorted(students_club.items()))


def main():

    output_file = open("results.txt", "w")

    output_file.write("--- SCRABBLED STRING ---\n")
    output_file.write(scramble_string("AUTOMATION") + "\n")

    output_file.write("--- SORTED COURSES ---\n")
    courses = (('CS101', 50), ('MA202', 35), ('EE301', 45), ('PY451', 30))
    output_file.write(str(sort_courses(courses)) + "\n")

    output_file.write("--- SET OPERATIONS ---\n")
    robotics_club = [ "Kunal" , "Aditi" , "Rohan" , "Priya" , "Vikram" ]
    ai_club = [ "Priya" , "Sameer" , "Aditi" , "Neha" , "Rohan" ]
    I1, U1, D1 = setops(robotics_club, ai_club)
    output_file.write("Intersection: " + str(I1) + "\n")
    output_file.write("Union: " + str(U1) + "\n")
    output_file.write("Difference: " + str(D1) + "\n")

    output_file.write("--- STUDENT DICTIONARY ---\n")
    output_file.write(str(create_dict(robotics_club, ai_club)))

    output_file.close()

if __name__ == "__main__":
    main()