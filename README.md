_This project has been created as part of the 42 curriculum by <hnioo>._

## Description

**Pipex** is a project that replicates the behavior of the shell pipeline operator (`|`) in C. The goal of this project is to deepen the understanding of UNIX mechanisms, specifically **pipes**, **processes (forking)**, **file descriptors**, and **redirection**.

The program simulates the following shell command:

Bash
< infile cmd1 | cmd2 > outfile

It takes an input file, passes its content through the first command, pipes the output of the first command into the second command, and finally saves the result into an output file.

## Instructions

### Compilation

The project includes a `Makefile` that compiles the source code into an executable named `pipex`. To compile, run:

Bash
make

### Usage

Run the executable using the following syntax:

Bash
./pipex <infile> <cmd1> <cmd2> <outfile>
-   **infile**: The file to read from.
    
-   **cmd1**: The first shell command (with arguments in quotes).
    
-   **cmd2**: The second shell command (with arguments in quotes).
    
-   **outfile**: The file where the final output will be saved.
    

**Example:**
./pipex input.txt "grep hello" "wc -l" output.txt

This is equivalent to: `< input.txt grep hello | wc -l > output.txt`

## Technical Choices

-   **Process Management**: The program uses `fork()` to create two child processes, ensuring that both commands can run concurrently.
    
-   **Piping**: A single pipe is created using `pipe()`. The write-end is connected to the first child’s `STDOUT`, and the read-end is connected to the second child’s `STDIN` via `dup2()`.
    
-   **Path Resolution**: The program manually parses the `PATH` environment variable from `envp` to find the absolute path of the commands provided.
    

## Resources

-   [The Linux Documentation Project - Pipes](https://tldp.org/LDP/lpg/node8.html)
    
-   [Unix System Calls (fork, pipe, dup2, execve)](https://man7.org/linux/man-pages/)
    
-   [Understanding the PATH environment variable](https://en.wikipedia.org/wiki/PATH_(variable))
    


#### AI Usage

AI was utilized as a technical consultant throughout the development process to ensure the robustness and efficiency of the implementation. Specifically:

-   **Architecture & Data Design**: Used to brainstorm the `t_data` structure to ensure all necessary file descriptors and pointers were centralized for leak-free memory management.
    
-   **Edge Case Analysis**: Used to identify potential failure points in the process lifecycle, such as handling `execve` failures and ensuring child processes exit with the correct UNIX status codes (126, 127).
    
-   **Debugging Logic**: Assisted in the conceptual validation of the `dup2` redirection sequence to ensure no race conditions occurred between the two child processes.
    
-   **Documentation & README**: Leveraged to structure technical explanations and ensure the documentation met the specific formatting requirements of the project subject.