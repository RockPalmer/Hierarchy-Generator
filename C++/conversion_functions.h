#ifndef _CONVERSION_FUNCTIONS_H_
#define _CONVERSION_FUNCTIONS_H_

#include <string>
#include <set>

#include "AST.h"
#include "Reference.h"

Reference ASTtoReference(const AST& ast);
Identifier ASTtoIdentifier(const AST& ast);
std::set<std::string> ASTtoNameList(const AST& ast);
std::string ASTtoName(const AST& ast);
ArgumentList ASTtoArgumentList(const AST& ast);
Argument ASTtoArgument(const AST& ast);
Argument ASTtoNonInheritingArgument(const AST& ast);
Argument ASTtoNonInstanceArgument(const AST& ast);
std::vector<Reference> ASTtoUnion(const AST& ast);
std::vector<Reference> ASTtoIntersection(const AST& ast);

bool isReference(const AST& ast);
bool isIdentifier(const AST& ast);
bool isIndex(const AST& ast);
bool isNameList(const AST& ast);
bool isName(const AST& ast);
bool isArgumentList(const AST& ast);
bool isArgument(const AST& ast);
bool isNonInheritingArgument(const AST& ast);
bool isNonInstanceArgument(const AST& ast);
bool isUnion(const AST& ast);
bool isIntersection(const AST& ast);

#endif