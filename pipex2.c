int  main(int argc, char **argv, char **envp)
{
  pid_t  pid;
  int    i;
  int    fd[2];
  int    *retour;

  i = 0;
  while (i < argc - 3)
  {
    if (i == 0)
      fd[0] = open(argv[1], O_RDONLY); //ainsi si on lit depuis le pipe, on va lire notre file1
    if (pipe(fd) == -1) //on cree un pipe
    {
      perror("pipe:");
      exit(EXIT_FAILURE);
    }
    pid = fork();
    if (pid == 0) 
    {
      close(1);
      dup2(fp[1], 1); //on "redirigie" la sortie standart dans notre pipe. Maintenant, si on écrit sur fd = 1, on écrit sur notre pipe.
      dup2(fd[0], 0); //on "redirigie" l'entrée standart dans notre pipe. Maintenant, si on lit sur fd = 0, on lit sur notre pipe (donc sur file1).
      close(fp[0]); //?? cf système unix
      close(fp[1]);
      execve(strjoin("usr/bin", argv[i + 2]), arguments, envp); //xecve met son résultat dans la sortie standart, donc dans ce pipe. ! execve ne peut pas lire et écrire depuis le même pipe car si elle écrit depuis pipe1 dont bout écriture pas fermé elle n'arrête pas sa lecture !!!
      perror("execve:");
      exit(EXIT_FAILURE);
    }
    waitpid(pid, &retour, );
    #une fois que le fils a fini, le résultat de execve est dans le tube.
    i++;
}
ft_writefd(fd[0]); //on écrit ce qu'il se trouve dans le pipe vers l'entrée standart
close(fp[0]);
close(fp[1]);
return (0);
}
