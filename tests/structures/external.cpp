// Structure types and fields use stable names so extensions can share them.
ldpl_structure_PERSON SHARED;

void POPULATE()
{
    SHARED.VAR_NAME = "From C++";
    SHARED.VAR_AGE = 7;
}

void APPEND_TO_NAME()
{
    SHARED.VAR_NAME += ldpl_text(" and LDPL");
}

void APPEND_STRING_TO_NAME()
{
    SHARED.VAR_NAME += std::string("!");
}

void APPEND_LITERAL_TO_NAME()
{
    SHARED.VAR_NAME += " Rawrrr!";
}
