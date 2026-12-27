#include "shell.h"

/**
 * get_path - finds the value of PATH in the environment
 *
 * Return: the value of PATH, or NULL if it is not set
 */
char *get_path(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * search_path - looks for a command in every directory of PATH
 * @command: the command name
 *
 * Return: the full path (must be freed) of the first file that can run,
 * else of a file that cannot run, or NULL if not found
 */
char *search_path(char *command)
{
	char *dir = get_path();
	char *full, *denied = NULL;
	struct stat st;
	int len;

	while (dir != NULL)
	{
		len = strcspn(dir, ":");
		full = malloc(len + strlen(command) + 3);
		if (full == NULL)
			break;

		/* an empty directory in PATH means the current one */
		if (len == 0)
			sprintf(full, "./%s", command);
		else
			sprintf(full, "%.*s/%s", len, dir, command);

		if (stat(full, &st) == 0 && S_ISREG(st.st_mode))
		{
			if (access(full, X_OK) == 0)
			{
				free(denied);
				return (full);
			}
			/* like sh, keep it to report "Permission denied" */
			if (denied == NULL)
				denied = strdup(full);
		}
		free(full);

		dir = strchr(dir, ':');
		if (dir != NULL)
			dir++;
	}
	return (denied);
}

/**
 * find_command - gets the path of the program to run
 * @command: the first word of the command line
 *
 * Return: the path (must be freed), or NULL if it does not exist
 */
char *find_command(char *command)
{
	struct stat st;

	if (strchr(command, '/') == NULL)
		return (search_path(command));

	if (stat(command, &st) == 0)
		return (strdup(command));

	return (NULL);
}
