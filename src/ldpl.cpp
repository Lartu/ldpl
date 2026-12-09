// +=============================================+
// |                                             |
// |          The __    ____  ____  __           |
// |             / /   / __ \/ __ \/ /           |
// |            / /   / / / / /_/ / /            |
// |           / /___/ /_/ / ____/ /___          |
// |          /_____/_____/_/   /_____/          |
// |               Programming Language          |
// |          http://www.ldpl-lang.org/          |
// |                                             |
// +=============================================+

// +------------------+
// | --- Includes --- |
// +------------------+
#include "ldpl.h"

#include "aux/aux_c_format.cpp"     // Contains auxiliary functions that turn LDPL identifiers / expressions into C / C++ identifiers / expressions
#include "aux/aux_expression.cpp"   // Typed, composable LDPL expressions
#include "aux/aux_code.cpp"         // Contains auxiliary functions that add C++ code to the generated C++ file
#include "aux/aux_compile_line.cpp" // Contains the behemoth compile_line function that pattern-matches lines and compiles them
#include "aux/aux_container.cpp"    // Contains auxiliary functions to split and access [multi]containers
#include "aux/aux_format.cpp"       // Contains auxiliary functions that do text or number formatting
#include "aux/aux_info.cpp"         // Contains auxiliary functions that display information about the compiler and the system
#include "aux/aux_line_like.cpp"    // Contains the line_like function used for pattern matching lines
#include "aux/aux_state.cpp"        // Contains auxiliary functions that check the current compilation state
#include "aux/aux_tokenizer.cpp"    // Contains functions used to tokenize an LDPL source file
#include "aux/aux_typecheck.cpp"    // Contains auxiliary functions to check data type compliance

// +----------------------------+
// | --- Main Aux Functions --- |
// +----------------------------+

static vector<string> read_source_lines(istream &source)
{
    vector<string> lines;
    string line;
    while (getline(source, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        lines.push_back(line);
    }
    return lines;
}

static string default_executable_path(const string &source)
{
    if (source.empty())
        return "ldpl-output-bin";

    const string path = expandHomeDirectory(source);
#ifdef _WIN32
    const size_t separator = path.find_last_of("/\\");
#else
    const size_t separator = path.find_last_of('/');
#endif
    const size_t name_start = separator == string::npos ? 0 : separator + 1;
    const size_t extension = path.find_last_of('.');
    if (extension != string::npos && extension > name_start)
        return path.substr(0, extension) + "-bin";
    return path + "-bin";
}

static string quote_output_path(const string &path)
{
#ifdef _WIN32
    return "\"" + path + "\"";
#else
    string quoted = "'";
    for (char character : path)
    {
        if (character == '\'')
            quoted += "'\\''";
        else
            quoted += character;
    }
    return quoted + "'";
#endif
}

void load_and_compile(string &filename, compiler_state &state)
{
    // -- Loads a file and sends it to compilation --
    filename = expandHomeDirectory(filename);
    state.where.current_file = filename;
    ifstream file(filename);
    // Fail if the file couldn't be loaded
    if (!file.is_open())
        error("The file '" + filename + "' couldn't be loaded.");
    vector<string> lines = read_source_lines(file);
    bullet_msg("Compiling " + filename);
    compile(lines, state);
}

void accept_and_compile(compiler_state &state)
{
    // -- Accepts LDPL source code via standard input and sends it to compilation
    state.where.current_file = "standard input";
    vector<string> lines = read_source_lines(cin);
    bullet_msg("Compiling");
    compile(lines, state);
}

static bool ends_quote(string line)
{
    replace_whitespace(line);
    trim(line);
    for (char &letter : line)
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    return line == "END QUOTE";
}

static void predeclare_subprocedure_signatures(const vector<string> &lines,
                                               size_t procedure_line,
                                               compiler_state &state)
{
    bool in_quote = false;
    for (size_t i = procedure_line + 1; i < lines.size(); ++i)
    {
        string line = lines[i];
        if (in_quote)
        {
            if (ends_quote(line)) in_quote = false;
            continue;
        }
        replace_whitespace(line);
        trim(line);
        vector<string> tokens;
        code_location declaration_location{state.where.current_file, static_cast<int>(i + 1)};
        tokenize(line, tokens, declaration_location, true, ' ');
        // A quote can contain lines that look like sub-procedure declarations.
        const bool starts_quote =
            tokens.size() == 4 && tokens[0] == "IN" &&
            tokens[2] == "STORE" && tokens[3] == "QUOTE";
        const bool starts_trimmed_quote =
            tokens.size() == 5 && tokens[0] == "IN" &&
            tokens[2] == "STORE" && tokens[3] == "TRIMMED" && tokens[4] == "QUOTE";
        const bool starts_old_quote =
            (tokens.size() == 4 && tokens[0] == "STORE" &&
             tokens[1] == "QUOTE" && tokens[2] == "IN") ||
            (tokens.size() == 5 && tokens[0] == "STORE" &&
             tokens[1] == "TRIMMED" && tokens[2] == "QUOTE" && tokens[3] == "IN");
        if (starts_quote || starts_trimmed_quote || starts_old_quote)
        {
            in_quote = true;
            continue;
        }
        if (tokens.size() < 2 ||
            (tokens[0] != "SUB-PROCEDURE" && tokens[0] != "SUB"))
            continue;

        const string name = resolved_subprocedure_name(tokens[1], state);
        if (state.subprocedure_returns.count(name) > 0 ||
            state.predeclared_subprocedure_parameters.count(name) > 0)
            badcode("Duplicate declaration for SUB-PROCEDURE \"" + name + "\"",
                    declaration_location);

        vector<unsigned int> return_type{0};
        if (tokens.size() > 2)
        {
            if (tokens[2] != "RETURNS" ||
                !parse_declared_type(tokens, 3, tokens.size(), state, return_type))
                badcode("Malformed return type for SUB-PROCEDURE \"" + name + "\"",
                        declaration_location);
        }
        state.subprocedure_returns[name] = return_type;

        vector<vector<unsigned int>> parameter_types;
        vector<bool> parameter_references;
        size_t j = i + 1;
        if (j < lines.size())
        {
            string section_line = lines[j];
            replace_whitespace(section_line);
            trim(section_line);
            vector<string> section_tokens;
            code_location section_location{state.where.current_file, static_cast<int>(j + 1)};
            tokenize(section_line, section_tokens, section_location, true, ' ');
            if ((section_tokens.size() == 1 &&
                 section_tokens[0] == "PARAMETERS:") ||
                (section_tokens.size() == 3 && section_tokens[0] == "--" &&
                 section_tokens[1] == "PARAMETERS" && section_tokens[2] == "--"))
            {
                for (++j; j < lines.size(); ++j)
                {
                    string parameter_line = lines[j];
                    replace_whitespace(parameter_line);
                    trim(parameter_line);
                    vector<string> parameter_tokens;
                    code_location parameter_location{state.where.current_file, static_cast<int>(j + 1)};
                    tokenize(parameter_line, parameter_tokens, parameter_location, true, ' ');
                    if (parameter_tokens.empty()) continue;
                    if ((parameter_tokens.size() == 1 &&
                         parameter_tokens[0] == "PROCEDURE") ||
                        (parameter_tokens.size() >= 2 && parameter_tokens[0] == "LOCAL" &&
                         parameter_tokens[1] == "DATA:") ||
                        (parameter_tokens.size() >= 3 && parameter_tokens[0] == "--" &&
                         (parameter_tokens[1] == "PROCEDURE" ||
                          parameter_tokens[1] == "LOCAL")))
                        break;
                    if (parameter_tokens.size() < 3 || parameter_tokens[1] != "IS")
                        badcode("Malformed parameter declaration in SUB-PROCEDURE \"" +
                                    name + "\"",
                                parameter_location);
                    vector<unsigned int> parameter_type;
                    size_t type_begin = 2;
                    bool reference = false;
                    if (parameter_tokens[type_begin] == "REFERENCE")
                    {
                        reference = true;
                        ++type_begin;
                    }
                    if (!parse_declared_type(parameter_tokens, type_begin,
                                             parameter_tokens.size(), state,
                                             parameter_type))
                        badcode("Unknown parameter type in SUB-PROCEDURE \"" + name +
                                    "\"",
                                parameter_location);
                    parameter_types.push_back(parameter_type);
                    parameter_references.push_back(reference);
                }
            }
        }
        state.predeclared_subprocedure_parameters[name] = parameter_types;
        state.subprocedure_parameter_references[name] = parameter_references;

        string prototype = state.get_c_type(return_type) + " " +
                           fix_identifier(name, false) + "(";
        if (return_type == vector<unsigned int>{0}) prototype = "void " +
                           fix_identifier(name, false) + "(";
        for (size_t parameter = 0; parameter < parameter_types.size(); ++parameter)
        {
            prototype += state.get_c_type(parameter_types[parameter]);
            if (return_type == vector<unsigned int>{0} ||
                parameter_references[parameter])
                prototype += "&";
            if (parameter + 1 < parameter_types.size()) prototype += ", ";
        }
        prototype += ");";
        state.add_var_code(prototype);
        state.emitted_subprocedure_prototypes[name] = true;
    }
}

void compile(vector<string> &lines, compiler_state &state)
{
    // -- Takes a vector of LDPL source lines and compiles them to C++ --
    bool signatures_scanned = false;
    // For each line in the source code
    for (size_t line_num = 1; line_num <= lines.size(); ++line_num)
    {
        string &line = lines[line_num - 1];
        state.where.current_line = line_num;

        if (state.open_quote)
        {
            if (ends_quote(line))
            {
                state.open_quote = false;
                state.trim_quote_lines = false;
                string &last = state.current_subprocedure != ""
                                   ? state.subroutine_code.back()
                                   : state.output_code.back();
                const size_t newline = last.rfind("\\n");
                if (newline != string::npos)
                    last.erase(newline, 2);
                last += ";";
                continue;
            }

            if (state.trim_quote_lines)
                trim(line);
            escape_c_quotes(escape_c_backslashes(line));
            size_t carriage_return = line.find('\r');
            while (carriage_return != string::npos)
            {
                line.replace(carriage_return, 1, "\\r");
                carriage_return = line.find('\r', carriage_return + 2);
            }
            state.add_code("\"\" \"" + line + "\\n\"", state.where);
            continue;
        }

        replace_whitespace(line);
        trim(line);
        // Split line in various tokens
        vector<string> tokens;
        tokenize(line, tokens, state.where, true, ' ');
        for (string &token : tokens)
        {
            // ASCII Table
            if (token == "CRLF")
            {
                token = "\"\\r\\n\"";
            }
            else if (token == "LF")
            {
                token = "\"\\n\"";
            }
            else if (token == "CR")
            {
                token = "\"\\r\"";
            }
            else if (token == "ASCII_SOH") // Start of Heading
            {
                token = "\"" + std::string(1, (char)1) + "\"";
            }
            else if (token == "ASCII_STX") // Start of Text
            {
                token = "\"" + std::string(1, (char)2) + "\"";
            }
            else if (token == "ASCII_ETX") // End of Text
            {
                token = "\"" + std::string(1, (char)3) + "\"";
            }
            else if (token == "ASCII_EOT") // End of Transmission
            {
                token = "\"" + std::string(1, (char)4) + "\"";
            }
            else if (token == "ASCII_ENQ") // Enquiry
            {
                token = "\"" + std::string(1, (char)5) + "\"";
            }
            else if (token == "ASCII_ACK") // Acknowledge
            {
                token = "\"" + std::string(1, (char)6) + "\"";
            }
            else if (token == "ASCII_BEL") // Bell
            {
                token = "\"" + std::string(1, (char)7) + "\"";
            }
            else if (token == "ASCII_BS") // Backspace
            {
                token = "\"" + std::string(1, (char)8) + "\"";
            }
            else if (token == "ASCII_HT") // Horizontal Tab
            {
                token = "\"" + std::string(1, (char)9) + "\"";
            }
            else if (token == "ASCII_LF") // Line Feed
            {
                token = "\"" + std::string(1, (char)10) + "\"";
            }
            else if (token == "ASCII_VT") // Vertical Tabulation
            {
                token = "\"" + std::string(1, (char)11) + "\"";
            }
            else if (token == "ASCII_FF") // Form Feed
            {
                token = "\"" + std::string(1, (char)12) + "\"";
            }
            else if (token == "ASCII_CR") // Carriage Return
            {
                token = "\"" + std::string(1, (char)13) + "\"";
            }
            else if (token == "ASCII_SO") // Shift Out
            {
                token = "\"" + std::string(1, (char)14) + "\"";
            }
            else if (token == "ASCII_SI") // Shift In
            {
                token = "\"" + std::string(1, (char)15) + "\"";
            }
            else if (token == "ASCII_DLE") // Data Link Escape
            {
                token = "\"" + std::string(1, (char)16) + "\"";
            }
            else if (token == "ASCII_DC1") // Device Control One
            {
                token = "\"" + std::string(1, (char)17) + "\"";
            }
            else if (token == "ASCII_DC2") // Device Control Two
            {
                token = "\"" + std::string(1, (char)18) + "\"";
            }
            else if (token == "ASCII_DC3") // Device Control Three
            {
                token = "\"" + std::string(1, (char)19) + "\"";
            }
            else if (token == "ASCII_DC4") // Device Control Four
            {
                token = "\"" + std::string(1, (char)20) + "\"";
            }
            else if (token == "ASCII_NAK") // Negative Acknowledge
            {
                token = "\"" + std::string(1, (char)21) + "\"";
            }
            else if (token == "ASCII_SYN") // Synchronous Idle
            {
                token = "\"" + std::string(1, (char)22) + "\"";
            }
            else if (token == "ASCII_ETB") // End of Transmission Block
            {
                token = "\"" + std::string(1, (char)23) + "\"";
            }
            else if (token == "ASCII_CAN") // Cancel
            {
                token = "\"" + std::string(1, (char)24) + "\"";
            }
            else if (token == "ASCII_EM") // End of Medium
            {
                token = "\"" + std::string(1, (char)25) + "\"";
            }
            else if (token == "ASCII_SUB") // Substitute
            {
                token = "\"" + std::string(1, (char)26) + "\"";
            }
            else if (token == "ASCII_ESC") // Escape
            {
                token = "\"" + std::string(1, (char)27) + "\"";
            }
            else if (token == "ASCII_FS") // File Separator
            {
                token = "\"" + std::string(1, (char)28) + "\"";
            }
            else if (token == "ASCII_GS") // Group Separator
            {
                token = "\"" + std::string(1, (char)29) + "\"";
            }
            else if (token == "ASCII_RS") // Record Separator
            {
                token = "\"" + std::string(1, (char)30) + "\"";
            }
            else if (token == "ASCII_US") // Unit Separator
            {
                token = "\"" + std::string(1, (char)31) + "\"";
            }
            else if (token == "ASCII_SP") // Space
            {
                token = "\"" + std::string(1, (char)32) + "\"";
            }
            else if (token == "ASCII_DEL") // Delete
            {
                token = "\"" + std::string(1, (char)127) + "\"";
            }
        }
        if (tokens.size() == 0)
            continue;
        if (!signatures_scanned && state.current_subprocedure == "" &&
            ((tokens.size() == 1 && tokens[0] == "PROCEDURE") ||
             (tokens.size() == 3 && tokens[0] == "--" &&
              tokens[1] == "PROCEDURE" && tokens[2] == "--")))
        {
            predeclare_subprocedure_signatures(lines, line_num - 1, state);
            signatures_scanned = true;
        }
        compile_line(tokens, state);
        bool error_boundary =
            (tokens.size() == 1 && tokens[0] == "TRY") ||
            (tokens.size() == 2 && tokens[0] == "ON" && tokens[1] == "ERROR") ||
            (tokens.size() == 2 && tokens[0] == "END" && tokens[1] == "TRY");
        if (!state.open_quote && state.try_body_depth > 0 && state.error_handler_depth == 0 &&
            !error_boundary)
            state.add_code("if (VAR_ERRORCODE != 0) throw ldpl_error_signal();",
                           state.where);
    }
    if (state.open_quote)
        error("a QUOTE block was not terminated.");
    if (state.current_structure != "")
        error("the STRUCTURE \"" + state.current_structure +
              "\" was not terminated.");
    if (state.closing_subprocedure())
        error("a SUB-PROCEDURE block was not terminated.");
    if (state.closing_if())
        error("a IF block was not terminated.");
    if (state.closing_loop())
        error("a WHILE or FOR block was not terminated.");
    if (state.try_body_depth > 0 || state.error_handler_depth > 0)
        error("a TRY block was not terminated.");
}

// +-----------------------+
// | --- Main Function --- |
// +-----------------------+

int main(int argc, const char *argv[])
{
    // Get command line arguments as string vector
    vector<string> args(argv + 1, argv + argc);

    // Check if the user requested version or help information
    if (contains_any(args, {"-v", "--version"}))
    {
        displayVersionInfo();
        return 0;
    }
    else if (contains_any(args, {"-h", "--help"}))
    {
        displayHelpInfo();
        return 0;
    }

    // Define local variables that will be used for compilation
    compiler_state
        state; // Compiler state (holds variables, sections, functions, etc)
    vector<string> files_to_compile;
#ifdef STATIC_BUILDS
    bool no_static = false;
#endif
    string output_filename = "";
    string final_filename = "";

    // Check command line arguments
    if (args.size() >= 1)
    {
        for (string &arg : args)
        {
            if (arg.size() >= 1 && arg[0] != '-')
            {
                if (output_filename == "")
                    output_filename = arg;
                if (files_to_compile.size() > 0)
                {
                    warning(
                        "passing multiple LDPL source files to the\ncompiler is "
                        "deprecated and may be removed in the future.\nPlease use the "
                        "IMPORT statement instead.");
                }
                files_to_compile.push_back(arg);
            }
            else if (arg == "-r")
            {
                show_ir = true;
            }
#ifdef STATIC_BUILDS
            else if (arg == "-n" || arg == "--non-static")
            {
                no_static = true;
            }
#endif
            else if (arg == "-o" || arg == "-o=")
            {
                error("Give -o an output name, like -o=hello.");
            }
            else if (arg == "-i" || arg == "-i=")
            {
                error("Give -i a file name, like -i=helper.ldpl.");
            }
            else if (arg == "-f" || arg == "-f=")
            {
                error("Give -f a C++ compiler option, like -f=-O2.");
            }
            else if (arg.substr(0, 3) == "-o=")
            {
                final_filename = arg.substr(3);
            }
            else if (arg.substr(0, 3) == "-i=")
            {
                if (((arg.length() > 5) &&
                     (0 == arg.compare(arg.length() - 5, 5, ".ldpl"))) ||
                    ((arg.length() > 4) &&
                     (0 == arg.compare(arg.length() - 4, 4, ".lsc"))))
                {
                    if (files_to_compile.size() > 0)
                    {
                        error("To compile more than one file, use the IMPORT statement.");
                    }
                    files_to_compile.push_back(arg.substr(3));
                }
                else
                {
                    // pass everything but .ldpl and .lsc files to the c++ compiler
                    extensions.push_back(arg.substr(3)); // kill -i= prefix
                }
            }
            else if (arg.substr(0, 3) == "-f=")
            {
                // pass flags to the c++ compiler (for example -f=-lSDL)
                extension_flags.push_back(arg.substr(3));
            }
            else if (arg == "-c")
            {
                files_to_compile.push_back(arg);
            }
            else
            {
                error("Unknown option '" + arg + "'. Run 'ldpl --help' to see the available options.");
            }
        }
    }

    if (files_to_compile.empty())
        error("Which file should I compile? Try 'ldpl hello.ldpl', or run 'ldpl --help'.");

    // Add default initialization code to the generated source
    state.add_code("int main(int argc, char *argv[]){");
    state.add_code("cout.precision(numeric_limits<ldpl_number>::digits10);");
    state.add_code("program_start_time = std::chrono::steady_clock::now();");
    state.add_var_code("struct ldpl_error_signal {};");

    // Add default variable declaration code to the generated code
    state.variables[""]["ARGV"] = {2, 3}; // List of text
    state.add_var_code("ldpl_list<graphemedText> " + fix_identifier("ARGV", true) + ";");
    state.variables[""]["ERRORCODE"] = {1}; // Declared in ldpl_lib.cpp
    state.variables[""]["ERRORTEXT"] = {2}; // Declared in ldpl_lib.cpp
    state.add_code("for(int i = 1; i < argc; ++i)");
    state.add_code(fix_identifier("ARGV", true) +
                   ".inner_collection.push_back(argv[i]);");

    // For each filename passed, compile each file into one big code
    for (string &filename : files_to_compile)
    {
        // Reset state section for this file
        state.section_state = 0;
        // If the filename was a filename or the user requested standard input
        if (filename != "-c")
        {
            bullet_msg("Loading " + filename);
            load_and_compile(filename, state);
        }
        else
        {
            bullet_msg("Waiting for standard input...");
            accept_and_compile(state);
        }
        // Fail if no procedure section was found
        if (state.section_state < 2)
            error("PROCEDURE section not found" +
                  (filename == "-c" ? "." : " in file '" + filename + "'."));
    }

    // Add return code to the generated main function
    state.add_code("return 0; \n}");

    // Add include for extensions
    if (!extensions.empty())
    {
        for (string &extension : extensions)
        {
            bullet_msg("Including C++ extension " + extension);
            state.add_code("#include \"" + extension + "\"");
        }
    }

    // If an expected subprocedure was not declared, raise an error
    if (state.expected_subprocedures.size() > 0)
        error("the subprocedure " + state.expected_subprocedures[0].first +
              " is called but never declared.");

    // If only to print the generated code (IR) was required
    if (show_ir)
    {
        cout << "#include \"" << LDPLLIBLOCATION << "/ldpl_lib.cpp\""
             << endl; // Add LDPL library
        for (string line : state.variable_code)
            cout << line << endl;
        for (string line : state.subroutine_code)
            cout << line << endl;
        for (string line : state.output_code)
            cout << line << endl;
        exit(0);
    }

    // Otherwise, save the generated code
    ofstream myfile;
    myfile.open("ldpl-temp.cpp");
    myfile << "#include \"" << LDPLLIBLOCATION << "/ldpl_lib.cpp\""
           << endl; // Add LDPL library
    for (string line : state.variable_code)
        myfile << line << endl;
    for (string line : state.subroutine_code)
        myfile << line << endl;
    for (string line : state.output_code)
        myfile << line << endl;
    myfile.close();

    if (final_filename.empty())
        final_filename = default_executable_path(output_filename);

    // Generate the C++ compilation command
    string compile_line =
        "c++ ldpl-temp.cpp -std=c++11 -w -O3 -o " + quote_output_path(final_filename);
#ifdef STATIC_BUILDS
    if (!no_static)
        compile_line += " -static-libgcc -static-libstdc++ ";
#endif
    if (!extension_flags.empty())
    {
        for (string &flag : extension_flags)
        {
            bullet_msg("using C++ switch " + flag);
            compile_line += " " + flag;
        }
    }

    // Compile the C++ code
    bullet_msg("Building " + final_filename);
    int compiled = system(compile_line.c_str());
#if defined(_WIN32)
    system("del ldpl-temp.cpp");
#else
    system("rm ldpl-temp.cpp");
#endif

    // Output if the code was compiled or not
    if (compiled == 0)
    {
        bullet_msg("Saved as " + final_filename);
        bullet_msg("\033[32;1mFile(s) compiled successfully.\033[0m");
    }
    else
    {
        error("compilation failed.");
    }
}
