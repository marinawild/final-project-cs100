 # Movie Recommender
 [![Movie Recommender](https://github.com/cs100/final-project-sec21-group1/actions/workflows/main.yml/badge.svg)](https://github.com/cs100/final-project-sec21-group1/actions/workflows/main.yml)
> Authors: [Hooman Masroor](https://github.com/HMasroor3), [Marina Wild](https://github.com/marinawild), [Arsenii Vasilev](https://github.com/arsushin), [Samantha Placito Melendrez](https://github.com/splacito12)

## Project Description
>   This project gave our team the opportunity to apply key concepts from our computer science coursework, including object-oriented programming, data structures, file I/O, unit tests and continuous integration. We implemented the project in c++, using a class-based design to organize program functionality into components like Movie, User, MovieManager, and MovieList.
>
> Our application runs through the command line interface and allows users to interact with a movie dataset using three main approaches:
- Filtering: Users can apply filters such as genre, language, release year, and director to view matching movies.
- Recommendations: Users can input the name of a movie they like, and the system returns a list of similar or related movies.
- Sorting: User can choose to sort the movie set by features like ratings, date, genre, director, etc.
>Additional features:
- A Watch Later list, for saving movies to view in the future
- A Watched List, where the user can add ratings and reviews to watched movies.
- A Favorites List, where they can add their top movies and also rate and review them
Our dataset is based on a kaggle dataset consisting of around 4600 movies, which includes attributes such as title, genre, actors, director, release year, and language.
>    We also used unit tests through Google Tests, Continuous Integration through Github Actions and Valgrind Memcheck to ensure our program functions as expected.
> 
### Navigation Diagram
![User diagram (1)](https://github.com/user-attachments/assets/96d528b8-61c2-4e3c-9ddb-36886bd7a561)


### Screen Layouts
![image](https://github.com/user-attachments/assets/c3512c08-0396-43ea-a75b-a13049a981ca)
![image](https://github.com/user-attachments/assets/9986a145-583b-473a-b971-6eee4030a556)
![image](https://github.com/user-attachments/assets/7bddcd14-577a-43d7-a6e9-dcf63a120605)
![image](https://github.com/user-attachments/assets/6ea239f8-f561-43b8-a602-d9e85913b41d)
![image](https://github.com/user-attachments/assets/204dfec7-f49b-454a-a88e-f9a3a58cdd23)

## Class Diagram
> ![UML CS100](https://github.com/user-attachments/assets/10f6e5d3-0c45-4e66-9455-ae4cfc0d83c5)
>
> In our project, we plan on implementing two classes: User and MovieList, and two structures: Movie and Date. Class User will have five data members and 3 methods. The data members are: two strings: username and password, and three vectors of Movie structure: favorites, alreadyWatched, and watchLater. The three methods are: addMovie to add a movie to one of the movie vectors, removeMovie to remove a movie from one of the movie vectors, and displayList to show all the members in one of the three movie vectors. Username and methods are public, and other data members are private. The MovieList class will have two data members and 5 methods. The two data members are vectors of structure Movie database and tempList. This class will have methods, such as a constructor, Print to display the movieList, Filter to filter the movies, Sort to sort the movies, and Reset to switch back to the initial list of movies. Both data members are private, and methods are public. The structure Movie will consist of 10 members: four strings: title, genre, language and director, three integers for id number, runtime and voteCount, one double for rating, one Date structure for releaseDate and a vector of strings for cast. The Date structure will consist of three integers: year, month and day. All data members of both structures are public. There is a composition association between Date structure and Movie structure, and between Movie structure and movieList class. The association between Movie structure and User class is an aggregation.
 
 > ## Phase III
 > 
## Updated Class Diagram
![UML CS100 drawio](https://github.com/user-attachments/assets/f9350c3e-ae33-4e05-8089-0eb8815836fc)

>
> One of the SOLID principles that we applied to our UML diagram was the single responsibility principle. We noticed that in our diagram, the MovieLis class was handling multiple responsibilities. Originally, we created the MovieList class to store a movie database, but we also had the class implement filtering, sorting, resetting, and searching functions. This shows a clear violation since it insinuates that the MovieList class had more than one reason to change. So, what we did to fix this violation was to create another class called the MovieManager class. The responsibility of this new class is to handle all of the functions such as sort, filter, reset, and search. This makes sure that MovieList only holds movie data while MovieManager handles the operations. These changes helped us focus on how to make a code that was not only more readable but also modular. So, by performing these changes, we not only have each class focusing on one task/responsibility but it also makes it much more simpler. 
> 
> Another SOLID principle that was applied was the open/closed principle. We noticed that in our sort function, we had used a switch statement in the function, which violates the OCP since we would’ve had to change the sort function in the MovieManager class. So, to fix this violation, we made the sort function into an abstract class that inherits from the classes under it based on what sort of movie component is called. By doing this, we ensure that when we add more components to the movie, in the future, we can create and implement a subclass without having to modify the existing code. 


 
 > ## Final deliverable
 > All group members will give a demo to the reader during lab time. ou should schedule your demo on Calendly with the same reader who took your second scrum meeting. The reader will check the demo and the project GitHub repository and ask a few questions to all the team members. 
 > Before the demo, you should do the following:
 > * Complete the sections below (i.e. Screenshots, Installation/Usage, Testing)
 > * Plan one more sprint (that you will not necessarily complete before the end of the quarter). Your In-progress and In-testing columns should be empty (you are not doing more work currently) but your TODO column should have a full sprint plan in it as you have done before. This should include any known bugs (there should be some) or new features you would like to add. These should appear as issues/cards on your Project board.
 > * Make sure your README file and Project board are up-to-date reflecting the current status of your project (e.g. any changes that you have made during the project such as changes to your class diagram). Previous versions should still be visible through your commit history.
>  * Each team member should also submit the Peer Evaluation Form on Canvas for this final phase. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for the final phase, and a description of their contributions. Remember that each team member should submit the form individually.
 
 ## Screenshots
![image](https://github.com/user-attachments/assets/ec0e3586-5e31-4343-aa75-a2c5e319f816)
![image](https://github.com/user-attachments/assets/aa99dd06-173d-4ff3-be0e-396b20ffbc31)
![image](https://github.com/user-attachments/assets/3a9f412f-4fc8-49a8-a94a-459eb815dd3a)
![image](https://github.com/user-attachments/assets/101822f2-1289-4189-93bc-b4e9e8024692)
![image](https://github.com/user-attachments/assets/cf729f1a-2112-49c7-a740-872585388c3a)
![image](https://github.com/user-attachments/assets/6189790a-fb0c-4371-b06a-1f0d675f1d04)
![image](https://github.com/user-attachments/assets/3d2cfb9a-6b38-4d36-b07e-7bc415a5ec3c)
![image](https://github.com/user-attachments/assets/8648c332-9948-4aa9-a910-c87404bdfb7b)
![image](https://github.com/user-attachments/assets/00189032-f852-4a46-88fe-0d93b89e7412)
 ## Installation/Usage
   ### REQUIREMENTS
   * Before you run and interact with the program you have to make sure you have the following:
      * Visual Studie Code/VsCode
        > Link: https://code.visualstudio.com/download
      * C++ extension for VsCode
        > Can be installed from Vscode.
        >    * Steps:
        >      1. Launch VsCode
        >      2. Open the extension tool by pressing on the extension icon that is on the left side of your screen or by using the keyboard shortcut: **Ctrl+Shift+X**
               3. Find the C++ extension published by Microsoft and install it.
      * A C++ compiler
      * Access to GitHub
        
  ### INSTALLATION INSTRUCTIONS
   * Clone the repository by using the following command on either the VsCode or computer CMD:
      > * How to open a terminal:
      >   * Shortcut: **Ctrl + (backtick)** for windows and **Cmd + (backtick)** for macOS
      >   * Hover your cursor over the view on the very top and then select terminal, from there click on new terminal
      > * Command:
      >   * git clone (HTTPS link)
      >   * Can be found in the green **code<>** tab that hovers close to the *About* on the front page

  * Open the folder in VsCode
    > * Select File -> Open Folder and then choose the directory
    > * If you haven’t already installed the necessary tools or compilers, VsCode will prompt you to install what is needed once you open one of .cpp files.

### USAGE INSTRUCTIONS
 * Build the program inVsCode terminal by doing the following:
   >  * Build the program in VsCode terminal by doing the following:
   >    *  cmake .
   >    *  make
 * Run the executable in the terminal by calling:
   > * ./bin/main
  * The moment the program runs you will be met with the following:

![Screenshot 2025-06-05 235010](https://github.com/user-attachments/assets/bb32f53b-e1d8-4ece-b431-d85985eae73f)
    
     Input your desired username
     
  * Once you type your username you will be shown the following menu:
    
![Screenshot 2025-06-05 234903](https://github.com/user-attachments/assets/5b8d7eb4-a6cf-4a4d-ad04-5055041581c7)

    From there, type the number associated with each option.
    For example: When you type '1' you will be shown:
    
 ![Screenshot 2025-06-05 235313](https://github.com/user-attachments/assets/4b37d923-f470-48fb-be0d-0307c5a20cbe)
 
    Type the letter associated with each filtering option

* So, in this program, you, as the user, will be able to do many things such as filter and sort your movies, get recommendations based off a movie that you input once prompted, manage your lists, rank and review movies, etc...


 ## Testing
 > Our project was tested and validated using unit tests and continuous integration, which includes a passing status badge at the top of the READ.me file. We wrote the unit tests using Google Tests and through this we were able to verify the functionaity of our program. We used the tests to determine whether our program was providing us with expected results. We set up continuous integration through Github Actions and through this we were able to automate the build and determine whether our program is passing everytime we merge a pull request to main or pull from main. Lastly, we used Valgrind memcheck to determine whether or not we had any memory leaks or other memory access related issues and we ultimately found that there were none.
 
