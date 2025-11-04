#ifndef GO_BUILD
#include "postgres.h"
#include "fmgr.h"
#include "utils/builtins.h"

PG_MODULE_MAGIC;

/* From Go shared library */
extern char *ProcessTextPlain(char *s, int len);

PG_FUNCTION_INFO_V1(process_text);

Datum
process_text(PG_FUNCTION_ARGS)
{
    text *input_text = PG_GETARG_TEXT_PP(0);
    char *input_cstring = text_to_cstring(input_text);
    int inlen = strlen(input_cstring);

    /* Call Go function (returns malloc'ed C string) */
    char *go_output = ProcessTextPlain(input_cstring, inlen);
    if (go_output == NULL)
        PG_RETURN_NULL();

    /* Convert to PostgreSQL text */
    text *pg_output = cstring_to_text(go_output);

    elog(INFO, "Calling Go function with: %s", input_cstring);
    elog(INFO, "Got result: %s", go_output);


    free(go_output);  /* free malloc'ed memory */
    PG_RETURN_TEXT_P(pg_output);
}
#endif
