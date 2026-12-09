// Split at delimiters outside strings. Keep quotes and escape sequences for C++.
void tokenize(string &line, vector<string> &tokens, code_location &where,
              bool uppercase, char delimiter)
{
  static const string valid_escapes = "\\\"0abtnvfre";
  bool in_string = false;
  string current_token;
  for (size_t i = 0; i < line.size(); ++i)
  {
    const char letter = line[i];
    if (!in_string && letter == '#')
      break;
    if (!in_string && letter == delimiter)
    {
      if (!current_token.empty())
        tokens.push_back(current_token);
      current_token.clear();
      continue;
    }
    if (letter == '"')
    {
      in_string = !in_string;
      current_token += letter;
    }
    else if (letter == '\\' && in_string)
    {
      if (i + 1 == line.size())
        badcode("Missing character after the backslash at the end of the line", where);
      const char escaped = line[++i];
      if (valid_escapes.find(escaped) == string::npos)
        badcode("Unknown escape sequence \\" + string(1, escaped), where);
      current_token += letter;
      current_token += escaped;
    }
    else
    {
      current_token += (uppercase && !in_string)
                           ? static_cast<char>(std::toupper(static_cast<unsigned char>(letter)))
                           : letter;
    }
  }

  if (in_string)
    badcode("Unterminated string. Add a closing double quote", where);
  if (!current_token.empty())
    tokens.push_back(current_token);
}
