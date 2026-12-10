#ifndef _PARSING_H_
#define _PARSING_H_

AST parse(const AST& ast);
AST parseBinary(const AST& ast,const size_t index);
AST parseGroupers(const AST& tokens);
AST parseNoSpace(const AST& ast);
AST parseUnary(const AST& ast);
AST squash(const AST& ast);
AST tokenize(const AST& ast);
bool endsWithObject(const AST& ast);
bool isObject(const AST& value);
bool startsWithObject(const AST& ast);
int main();
std::string ltrim(const std::string value);
std::string rtrim(const std::string value);
std::string trim(const std::string value);
std::string uppercase(const std::string value);
void dn();
void handleCommand(const std::string value);
void prt(std::string value);
void up();

#endif