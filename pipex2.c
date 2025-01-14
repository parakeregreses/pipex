int  main(int argc, char **argv, char **envp)
{
  pid_t  pid;
  int    i;
  int    fd[2];
  int    *retour;

  i = 0;
  while (i < argc - 3)
  {
    pid = fork();
    pipe(fd);
    if (pid == 0) 
    {
      close(1);
      dup2(fp[1], 1); #on redirigie la sortie standart dans notre pipe
      close(fp[0]);
      close(fp[1]);
      execve(strjoin("usr/bin", argv[i + 2]), arguments, envp); #execve met son résultat dans la sortie standart, donc dans ce pipe.
      perror(NULL);
      exit(status);
    }
    waitpid(pid, &retour, );
    i++;
}
