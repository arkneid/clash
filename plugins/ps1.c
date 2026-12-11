// includes
#include <stdlib.h>

extern const char *PROMPT;

void ps1Definition()
{
	char *ps1Content = getenv("PS1");
	if (ps1Content != NULL)
	{
		PROMPT = ps1Content;
	}
}

void ignite_plugin()
{
	ps1Definition();
}
