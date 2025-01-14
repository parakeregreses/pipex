#include "pipex.h"
#include <stdio.h>

int  main(int argc, char **argv, char **envp)
{
  pid_t  pid;
  int    i;
  int    fd1[2];
  int    fd2[2];
  int    retour;
  char	**arguments;

  i = 0;
  while (i < argc - 3)
  {
    if (i == 0)
      fd1[0] = open(argv[1], O_RDONLY); //ainsi si on lit depuis le pipe1, on va lire notre file1
    if (pipe(fd1) == -1) //on cree un pipe1 pour que execve lise
    {
      perror("pipe:");
      exit(EXIT_FAILURE);
    }
    if (pipe(fd2) == -1) //on cree un pipe2 pour que execve écrive
    {
      perror("pipe:");
      exit(EXIT_FAILURE);
    }
    pid = fork();
    if (pid == 0) 
    {
      close(0);
      dup2(fd1[0], 0); //on "redirigie" l'entrée standart dans notre pipe. Maintenant, si on lit sur fd1 = 0, on lit sur notre pipe1 (donc sur file1).
      close(fd1[1]);

      close(1);
      dup2(fd2[1], 1); //on "redirigie" la sortie standart dans notre pipe2. Maintenant, si on écrit sur fd = 1, on écrit sur notre pipe2.
      close(fd2[0]);

		arguments = NULL;
      execve(ft_strjoinfree("usr/bin", argv[i + 2]), arguments, envp); //execve lit depuis fd=0 (pipe1) et met son résultat dans fd=1 (pipe2).
      perror("execve:");
      exit(EXIT_FAILURE);
    }
    waitpid(pid, &retour, 1);
    //une fois que le fils a fini, le résultat de execve est dans le tube2.
    // ft_transfert(fd1, fd2); //on met les données du tube d'écriture (pipe2) dans le tube de lecture (pipe1)
    i++;
}
// ft_writefd(fd1[0]); //on écrit ce qu'il se trouve dans le pipe vers l'entrée standart
close(fd1[0]);
close(fd1[1]);
close(fd2[0]);
close(fd2[1]);
return (0);
}
