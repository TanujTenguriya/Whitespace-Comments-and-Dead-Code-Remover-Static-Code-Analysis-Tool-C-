#include <bits/stdc++.h>
using namespace std;

// Remove // and /* */ comments
string removeComments(const string &code) {
    string out;
    bool block = false, line = false;

    for (size_t i = 0; i < code.size(); i++) {
        if (!block && !line && i + 1 < code.size() && code[i] == '/' && code[i + 1] == '/')
            line = true, i++;
        else if (!block && !line && i + 1 < code.size() && code[i] == '/' && code[i + 1] == '*')
            block = true, i++;
        else if (line && code[i] == '\n')
            line = false, out += '\n';
        else if (block && i + 1 < code.size() && code[i] == '*' && code[i + 1] == '/')
            block = false, i++;
        else if (!block && !line)
            out += code[i];
    }
    return out;
}

// Remove extra spaces but preserve newlines
string normalizeWhitespace(const string &code) {
    stringstream ss(code);
    string line, out;

    while (getline(ss, line)) {

        // Trim leading and trailing spaces
        string trimmed = line;
        trimmed.erase(trimmed.begin(),
                      find_if(trimmed.begin(), trimmed.end(),
                              [](unsigned char c){ return !isspace(c); }));
        trimmed.erase(find_if(trimmed.rbegin(), trimmed.rend(),
                              [](unsigned char c){ return !isspace(c); }).base(),
                      trimmed.end());

        if (trimmed.empty()) continue;

        string compressed;
        bool inSpace = false;
        for (char c : trimmed) {
            if (isspace((unsigned char)c)) {
                if (!inSpace) {
                    compressed += ' ';  // add only one space
                    inSpace = true;
                }
            } else {
                compressed += c;
                inSpace = false;
            }
        }

        out += compressed + "\n";
    }
    return out;
}


// Simple unused variable remover
string removeUnused(const string &code) {
    string out = code;

    // Simple variable declaration regex (single variable per line)
    regex varDecl(R"((int|float|double|char|long)\s+([A-Za-z_]\w*)\s*(=[^;]*)?;)");
    
    while (true) {
        string temp = out;
        vector<pair<string,string>> decls;  // {fullDeclaration, variableName}

        for (auto it = sregex_iterator(temp.begin(), temp.end(), varDecl);
             it != sregex_iterator(); ++it)
        {
            string fullDecl = (*it)[0];
            string varName  = (*it)[2];
            decls.push_back({fullDecl, varName});
        }

        bool removedAny = false;

        for (auto &d : decls) {
            string full = d.first;
            string var  = d.second;

            regex nameRegex("\\b" + var + "\\b");

            int count = distance(
                sregex_iterator(out.begin(), out.end(), nameRegex),
                sregex_iterator()
            );

            if (count <= 1) {
                size_t pos = out.find(full);
                if (pos != string::npos) {
                    out.erase(pos, full.size());
                    removedAny = true;
                }
            }
        }

        if (!removedAny) break;
    }

    return out;
}


// Remove unused functions if they never appear besides definition
string removeUnusedFunctions(const string &code) {
    string out = code;

    regex funcDecl(R"(([\w:<>\*&]+)\s+([A-Za-z_]\w*)\s*\([^)]*\)\s*\{)");

    while (true) {
        vector<pair<string,string>> decls;  // {signature, functionName}

        // Collect all functions 
        for (auto it = sregex_iterator(out.begin(), out.end(), funcDecl);
             it != sregex_iterator(); ++it)
        {
            string sig  = (*it)[0];
            string name = (*it)[2];

            if (name != "main")
                decls.push_back({sig, name});
        }

        bool removedAny = false;

        // Check usage of each function
        for (auto &d : decls) {
            string signature = d.first;
            string funcName  = d.second;

            regex nameRegex("\\b" + funcName + "\\b");

            int count = distance(
                sregex_iterator(out.begin(), out.end(), nameRegex),
                sregex_iterator()
            );

            if (count <= 1) {  
                size_t pos = out.find(signature);
                if (pos != string::npos) {

                    int brace = 0;
                    size_t j = pos;

                    for (; j < out.size(); j++) {
                        if (out[j] == '{') brace++;
                        else if (out[j] == '}') brace--;

                        if (brace == 0 && out[j] == '}')
                            break;
                    }

                    if (j < out.size()) {
                        out.erase(pos, j - pos + 1);
                        removedAny = true;
                    }
                }
            }
        }

        if (!removedAny) break;  
    }

    return out;
}


string removeEmptyBlocks(const string &code) {
    string out = code;

    // Regex to detect empty blocks
    regex emptyBlock(R"((if|for|while|switch)\s*\([^)]*\)\s*\{\s*\})");

    while (true) {
        auto it = sregex_iterator(out.begin(), out.end(), emptyBlock);
        if (it == sregex_iterator()) break;  // none found

        size_t pos = it->position();
        size_t len = it->length();

        // Find start of the line
        size_t lineStart = out.rfind('\n', pos);
        if (lineStart == string::npos) lineStart = 0;
        else lineStart += 1;

        // Find end of the line
        size_t lineEnd = out.find('\n', pos + len);
        if (lineEnd == string::npos) lineEnd = out.size();

        // Remove the entire line (not just empty block)
        out.erase(lineStart, lineEnd - lineStart + 1);
    }

    return out;
}


int main() {
    ifstream fin("input.cpp");
    ofstream fout("output.cpp");

    if (!fin) {
        cout << "Cannot open input.cpp\n";
        return 0;
    }

    string code((istreambuf_iterator<char>(fin)), istreambuf_iterator<char>());

    string noComments = removeComments(code);

    string noEmptyBlocks = removeEmptyBlocks(noComments); 

    string noVars     = removeUnused(noEmptyBlocks);
    string finalOut   = removeUnusedFunctions(noVars);
    finalOut = normalizeWhitespace(finalOut);

    fout << finalOut;
    return 0;
}
