# Lab 1: Getting to know the toolchain

This first Lab has the goal to get you started and help you to get more confidence in using the various tools needed to develop great Python code.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.

## 🟢 Section I: Your first steps in GitHub

1. Create a [Github](github.com) account.
2. (Optional) Register for the [Github Student Pack](https://education.github.com/pack) to increase your free Codespace limits.
3. Navigate to the GitHub repository [study-code](https://github.com/christian-braunagel/study-code).
4. Fork the GitHub repository.
5. Use GitHub Codespaces to open the repository remotely by selecting `Code > Codespaces > New with options`.
6. On the next page, open the `Python` configuration under `Dev container configuration` and create the codespace.
7. After the remote workspace opened, do some free exploration to get familiar with the setup.
8. Create a first Python program (e.g. copy the file code or the file helloWorld.py from the subfolder [solution](https://github.com/christian-braunagel/study-code/blob/main/courses/coding-in-Python/Lab_1/solution/helloWorld.py)).
9. Execute the program and verify that it runs successfully by one of the following options:
  - Press `Ctrl + F5` or use the menu `Run > Run Without Debugging`.
  - Press the **Run Python File** play button in the upper right corner of VS Code.
  - Run the command in the terminal with:
``` bash
python helloWorld.py
```
Note: You need to be in the same directory as the file helloWorld.py to execute it successfully.

10. After you finished, close the codespace again and stop it.

## 🟢 Section II (To be done): (Optional for DHBW Students) Working on a local computer in one of the pc labs

1. Login on one of the windows pc available in the used pc labs with your account and password.

__This section is still under construction and will be updated soon. For now, please follow the instructions in section I for GitHub codespaces or III to setup your own machine.__


## 🟡 Section III: (Optional) Setup the toolchain on your own machine
1. Install the latest version of [Python](https://www.python.org/downloads/) on your machine and verify the installation by checking the version in a terminal with the command:
``` bash
python --version
```
or under macOS/Linux:
``` bash
python3 --version
```
**Important**: Make sure to check the box "Add Python to PATH" during the installation process or add it manually afterwards.

2. Download and install [Visual Studio Code](https://code.visualstudio.com/download).
3. Verify the successful installation by opening VS Code e.g. by typing `code` in the terminal.
4. Open the Extensions view of Visual Studio Code by pressing `Ctrl + Shift + X` and search for Python. Install the [Python extension](https://marketplace.visualstudio.com/items?itemName=ms-python.python) in Visual Studio Code.
5. Verify the successful installation by creating or opening a Python file in VS Code (e.g. helloWorld.py from the Lab_01 solution folder) and run it by either of these option:
- Press `Ctrl + F5` or use the menu `Run > Run Without Debugging`.
- Press the green play button in the upper right corner of VS Code.
- Run the file in the terminal with the command:
``` bash
python helloWorld.py
```
Note: You need to be in the same directory as the file helloWorld.py to execute it successfully.

Note: You might be prompted to select the Python interpreter in VS Code. Choose the one you installed in step 1.

6. For the upcoming exercises, download and install [Git](https://git-scm.com/install/). Set VS Code as default editor and "main" as default branch name.

## 🟢 Section IV: Working in the terminal

For the following exercises, use can use either the bash terminal in Codespace or Git Bash installed on your machine.

1. Open your Bash terminal.
2. Verify in which directory you are currently located.
3. Print the content of the directory.
4. Create a directory with the name "terminal_challenge".
5. Move into the directory "terminal_challenge".
6. Again, verify in which directory you are currently located.
7. Inside of "terminal_challenge", create the following sub-directories: notes and results
8. Create a file in each folder: notes/input.txt and results/output.txt
9. Write in each file the current location the file is stored in.
10. Print the content of each file to the terminal. Start with notes/input.txt.
11. Delete each file first and then the complete directory "terminal_challenge".

## 🟢 Section V: Let's Git going

For the following exercises, use can use either the bash terminal in Codespace or Git Bash installed on your machine.

1. Open your Bash terminal.
2. Navigate to a directory of your choice.
3. Verify that this directory is not yet a Git repository.
4. Verify your global Git configuration and if not yet done, configure your user name and mail in Git.
5. Verify the correct configuration settings afterwards.
6. Initialize a new Git repo in this directory.

## 🟢 Section VI: A first commit

Follow-up section to section IV.

1. Create two new text files in your Git repository and verify the output of git status.
2. Move the two new text files into the Git staging area.
3. Verify the output of git status. What changed compared to the previous status?
4. Create a commit with a fitting commit message.
5. Verify the output of git status. What changed compared to the previous status?
6. Check the logs of git and the hash value of your new commit.

## 🟢 Section VII: Branch away

Follow-up section to section V.

1. Create a new branch called "lorem-ipsum".
2. Display all existing branches and then switch onto the new branch.
3. Create a new .txt-file. Navigate to the webpage [loremipsum.de](https://www.loremipsum.de/) and copy/paste some text into the file.
4. Verify git status and then move the changes to the staging area.
5. Verify git status again and then commit these changes.
6. Switch back to the main branch.
7. Create another branch called "absolute-wisdom" and __immediately__ switch over to it.
8. Create a new .txt-file. Navigate to the webpage [felipemotabr.github.io/rick-and-morty-ipsum-generator/](https://felipemotabr.github.io/rick-and-morty-ipsum-generator/) and copy/paste some text into the file.
9. Create a new commit for these changes.
10. Display all existing branches.

## 🟢 Section VIII: Merge it

Follow-up section to section VI.

1. Switch to the main branch and merge it with the branch "lorem-ipsum". 
2. Verify that the merge actually worked.
3. Create a new branch called "another-lorem-ipsum".
4. Switch to the branch and change the first line of the txt.-file which included the lorem ipsum text.
5. Commit the changes.
6. Switch to main and change the first line of the txt.-file which included the lorem ipsum text.
7. Try to merge main with "another-lorem-ipsum". What happens?
8. Resolve the conflict so that the changes from "another-lorem-ipsum" are preserved.

## 🟢 Section IX: Working with remote repositories

This section describes the process you should follow for the upcoming labs:

* create a branch on your forked repository
* do your work on the branch and commit it
* push it to your fork and merge it remotely
* pull back the changes to the local main branch

You can also use Codesspaces for these exercises starting with point 3.


1. Configure SSH for your GitHub account and your local machine.
2. Clone the forked repository [study-code](https://github.com/christian-braunagel/study-code) from section I to your local machine via ssh.
3. Open your local terminal and navigate to the cloned project.
4. Create a new branch.
5. Create a file called test.md in this branch and fill in some random numbers.
6. Commit the changes.
7. Push the changes to GitHub. What happened and why?
8. Resolve the issue as suggested by Git and perform the push successfully.
9. Navigate to your repository on github.com and create a Pull Request.
10. Check out the pull requests and the changes you pushed to GitHub before merging them.
11. Pull the merged changes from the remote repository to your local main branch.

## 🟢 Section X: Hello World!

Now, let's put everything of the above sections together and create your first running Python program.

Note: The steps below can be performed on your local machine or using GitHub Codespaces.
However, in the best case you tried both environments to know how to handle them.

1. If not yet done, clone the forked repository [study-code](https://github.com/christian-braunagel/study-code).
   * Note I: If you use a local machine, make sure you configured SSH for your GitHub account.
   * Note II: If you use GitHub codespaces, cloning is not neccessary because it is done automatically.
2. Create a new branch with a name of your choice.
3. Use the terminal and navigate into /courses/coding-in-Python/Lab_01/ and create a new folder called "mySolution".
   * Note I: If you use a local machine, use the Git Bash to perform these and following steps.
4. Navigate into "mySolution" and open VSCode with ``` code . ```
5. Create a new file called "helloWorld.py" and write a short Hello World Python-program.
6. Now run it with one of the following options:
- Press `Ctrl + F5` or use the menu `Run > Run Without Debugging`.
- Press the green play button in the upper right corner of VS Code.
- Run the file in the terminal with the command:
``` bash
python helloWorld.py
```

