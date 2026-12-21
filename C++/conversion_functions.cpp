#include "conversion_functions.h"

Reference ASTtoReference(const AST& ast) {
	if (isIdentifier(ast)) return Reference(ASTtoIdentifier(ast));
	if (
		ast.type == GROUPER &&
		ast.size() > 0 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[1] == Characters::GENERAL_CLOSE
	) return ASTtoReference(ast[0]);
	if (ast.op[0] == Characters::REFERENCE_DELIMITER) {
		Reference ref;
		for (const AST& a : ast) ref.push_back(ASTtoIdentifier(a));
		return ref;
	};
	return Reference(ASTtoReference(ast[0]),ASTtoIdentifier(ast[1]));
};
Identifier ASTtoIdentifier(const AST& ast) {
	if (isNameList(ast))
		return Identifier(ASTtoNameList(ast));
	if (isIndex(ast))
		return Identifier(ast.to_string());
	if (
		ast.type == GROUPER &&
		ast.size() > 0 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[1] == Characters::GENERAL_CLOSE
	) return ASTtoIdentifier(ast[0]);
	return Identifier(
		ASTtoNameList(ast[0]),
		ASTtoArgumentList(ast[1])
	);
};
std::set<std::string> ASTtoNameList(const AST& ast) {
	if (isName(ast))
		return {ASTtoName(ast)};
	if (ast.type == GROUPER && ast.op[0] == Characters::GENERAL_OPEN && ast.op[1] == Characters::GENERAL_OPEN)
		return ASTtoNameList(ast[0]);
	std::set<std::string> values;
	for (const AST& a : ast)
		values.insert(ASTtoName(a));
	return values;
};
std::string ASTtoName(const AST& ast) {
	if (ast.type == NONE)
		return ast.to_string();
	return ASTtoName(ast[0]);
};
ArgumentList ASTtoArgumentList(const AST& ast) {
	if (ast.size() == 0)
		return ArgumentList();
	if (isArgument(ast[0]))
		return ArgumentList(ASTtoArgument(ast[0]));
	if (ast[0].type == GROUPER)
		return ASTtoArgumentList(ast[0]);
	ArgumentList arguments;
	for (const AST& a : ast)
		arguments.push_back(ASTtoArgument(a));
	return arguments;
};
Argument ASTtoArgument(const AST& ast) {
	if (isNonInheritingArgument(ast))
		return ASTtoNonInheritingArgument(ast);
	if (ast.type == NONE)
		return Argument(ast.to_string());
	Argument argument = ASTtoNonInheritingArgument(ast[0]);
	std::set<Reference> references;
	if (isIntersection(ast[1]))
		references = ASTtoIntersection(ast[1]);
	else
		references.insert(ASTtoReference(ast[1]));
	return Argument(
		argument.name,
		argument.returns,
		references
	);
};
Argument ASTtoNonInheritingArgument(const AST& ast) {
	if (isNonInstanceArgument(ast))
		return ASTtoNonInstanceArgument(ast);
	Argument argument = ASTtoNonInstanceArgument(ast[0]);
	std::set<Reference> references;
	if (isUnion(ast[1]))
		references = ASTtoUnion(ast[1]);
	else
		references.insert(ASTtoReference(ast[1]));
	return Argument(
		argument.name,
		references,
		{}
	);
};
Argument ASTtoNonInstanceArgument(const AST& ast) {
	return Argument(ast.to_string());
};
std::vector<Reference> ASTtoUnion(const AST& ast) {
	std::vector<Reference> values;
	Reference ref;
	for (const AST& a : ast) {
		ref = ASTtoReference(a);
		if (values.find(ref) == values.end()) {
			values.push_back(ref);
		};
	};
	return values;
};
std::vector<Reference> ASTtoIntersection(const AST& ast) {
	std::vector<Reference> values;
	Reference ref;
	for (const AST& a : ast) {
		ref = ASTtoReference(a);
		if (values.find(ref) == values.end()) {
			values.push_back(ref);
		};
	};
	return values;
};

bool isReference(const AST& ast) {
	if (isIdentifier(ast)) return true;
	if (
		ast.type == GROUPER &&
		ast.size() > 0 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[1] == Characters::GENERAL_CLOSE
	) return isReference(ast[0]);
	if (ast.type != BINARY || ast.size() < 2 || ast.op.size() != 1) return false;
	if (ast.op[0] == Characters::REFERENCE_DELIMITER) {
		for (const AST& a : ast) if (!isIdentifier(a)) return false;
		return true;
	};
	if (ast.op[0] == Characters::ARGUMENT_REFERENCE_DELIMITER && ast.size() == 2) return isReference(ast[0]) && isIdentifier(ast[1]);
	return false;
};
bool isIdentifier(const AST& ast) {
	if (isNameList(ast) || isIndex(ast)) return true;
	if (
		ast.type == GROUPER &&
		ast.size() > 0 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[1] == Characters::GENERAL_CLOSE
	) return isIdentifier(ast[0]);
	return (
		ast.type == BINARY &&
		ast.op.size() == 1 &&
		ast.size() == 2 &&
		ast.op[0] == Characters::ARGUMENT_OPERATOR &&
		isNameList(ast[0]) &&
		isArgumentList(ast[1])
	);
};
bool isIndex(const AST& ast) {
	return ast.type == NONE && Characters::canBeIndex(ast.to_string());
};
bool isNameList(const AST& ast) {
	if (isName(ast)) return true;
	if (
		ast.type == GROUPER &&
		ast.size() == 1 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[0] == Characters::GENERAL_CLOSE
	) return isNameList(ast[0]);
	if (ast.type != BINARY || ast.op[0] != Characters::GENERAL_DELIMITER) return false;
	for (const AST& a : ast) if (!isName(a)) return false;
	return true;
};
bool isName(const AST& ast) {
	if (ast.type == NONE) return Characters::canBeName(ast.to_string());
	if (
		ast.type == GROUPER &&
		ast.size() == 1 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[0] == Characters::GENERAL_CLOSE
	) return isName(ast[0]);
	return false;
};
bool isArgumentList(const AST& ast) {
	if (ast.type != GROUPER || ast.op[0] != Characters::ARGUMENT_LIST_OPEN || ast.op[1] != Characters::ARGUMENT_LIST_CLOSE) return false;
	if (ast.size() == 0 || isArgument(ast[0])) return true;
	if (ast[0].type == GROUPER) return isArgumentList(ast[0]);
	if (ast[0].type == BINARY && ast.op[0] == Characters::GENERAL_DELIMITER) {
		for (const AST& a : ast) if (!isArgument(a)) return false;
		return true;
	};
	return false;
};
bool isArgument(const AST& ast) {
	if (isNonInheritingArgument(ast)) return true;
	if (
		ast.type == GROUPER &&
		ast.size() == 1 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[0] == Characters::GENERAL_CLOSE
	) return isArgument(ast[0]);
	if (ast.type == NONE) return ast.to_string() == Characters::POSITIONAL_DELIMITER || ast.to_string() == Characters::KEYWORD_DELIMITER;
	if (ast.type == BINARY && ast.size() == 2 && ast.op[0] == Characters::INHERIT_OPERATOR) return (
		isNonInheritingArgument(ast[0]) && (
			isIntersection(ast[1]) ||
			isReference(ast[1])
		)
	);
	return false;
};
bool isNonInheritingArgument(const AST& ast) {
	if (isNonInstanceArgument(ast)) return true;
	if (ast.type == BINARY && ast.size() == 2 && ast.op[0] == Characters::INSTANCE_OPERATOR) return (
		isNonInstanceArgument(ast[0]) && (
			isUnion(ast[1]) ||
			isReference(ast[1])
		)
	);
	return false;
};
bool isNonInstanceArgument(const AST& ast) {
	return (
		ast.type == NONE && isName(ast) ||
		(
			ast.type == LEFT_UNARY || ast.type == RIGHT_UNARY
		) && isName(ast[0])
	);
};
bool isUnion(const AST& ast) {
	if (
		ast.type == GROUPER &&
		ast.size() == 1 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[0] == Characters::GENERAL_CLOSE
	) return isUnion(ast[0]);
	if (ast.type != BINARY || ast.op[0] != Characters::UNION_OPERATOR) return false;
	for (const AST& a : ast) if (!isReference(a)) return false;
	return true;
};
bool isIntersection(const AST& ast) {
	if (
		ast.type == GROUPER &&
		ast.size() == 1 &&
		ast.op.size() == 2 &&
		ast.op[0] == Characters::GENERAL_OPEN &&
		ast.op[0] == Characters::GENERAL_CLOSE
	) return isIntersection(ast[0]);
	if (ast.type != BINARY || ast.op[0] != Characters::INTERSECTION_OPERATOR) return false;
	for (const AST& a : ast) if (!isReference(a)) return false;
	return true;
};