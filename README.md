# cs300
1. What was the problem you were solving in the projects for this course? </br>
We needed a solution that takes in a CSV of unknown size, parses the information into Courses with an ID, Title and prerequisite, then displays those courses to the user. This project also cleans the extraneous prerequisite that no-longer exist in the course CSV. </br>

2. How did you approach the problem? Consider why data structures are important to understand.  </br>
The problem was resolved via creation of a pseudocode system that showed the expected system functionality, as well as how that system would interact with the User.  We then built a C++ program that followed the pseudocode written.  I used HASH functionality to store each of the Course ID’s along with there Tittle and Prerequisites to a Node that is stored in the hashmap.  We could then quickly search the hashmap, and print from the hashmaps node tree to return the user requests.  This was used to search for specific courses, show all the courses and load these courses from the CSV.  The menu also allowed for existing via the number 9 which closes the program. </br>

3. How did you overcome any roadblocks you encountered while going through the activities or project?  </br>
Hashmap was all that was needed, with an object set at the pointer the hashmap creates, thus roadblocks would be making sure the system adhered to the expected functionality of the course given.  This is a general roadblock as customer expectations are part of building software.  Thus the largest roadblock will usually be translating those expectations into functionality.  </br>

4. How has your work on this project expanded your approach to designing software and developing programs?  </br>
I expanded my software design approach by better understanding how to minimize and hash the general considerations for IDS inside the hash function.  This helps greatly in removing replicated code. </br>

5. How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable? </br>
As a software developer its good to get back to the basics and refresh some of the simplify design concepts.  Thus this helped me to remember what a clean linked list, hashmap and binary tree look like.  As rarely if ever will these be encountered in a pure form when working.
