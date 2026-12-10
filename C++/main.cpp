#include <string>
#include <vector>
#include <set>
#include <map>
#include <sstream>
#include <iostream>
#include <cctype>
#include <tuple>
#include <algorithm>

#include "AST.h"
#include "Reference.h"
#include "characters.h"
#include "conversion_functions.h"

// g++ -o main main.cpp AST.cpp Reference.cpp characters.cpp conversion_functions.cpp

size_t TOP = 0;
size_t itera = 0;
size_t CURRENT = TOP;

std::vector<std::tuple<size_t,bool>> ENTITIES = {
	{0,false}
};
std::vector<std::tuple<size_t,std::string>> ENTITY_NAMES = {
	make_tuple(0,Characters::TOP_REFERENCE)
};
std::vector<std::tuple<size_t,size_t>> PARENTS;
std::vector<std::tuple<size_t,size_t>> RETURNS;
std::vector<std::tuple<size_t,size_t,size_t>> ATTRIBUTES;
std::vector<std::tuple<size_t,size_t,size_t>> ARGUMENTS;

AST parse(const AST& ast);
AST parseBinary(const AST& ast,const size_t index);
AST parseGroupers(const AST& tokens);
AST parseNoSpace(const AST& ast);
AST parseUnary(const AST& ast);
AST squash(const AST& ast);
AST tokenize(const AST& ast);
bool argumentMatches(const size_t argumentid,const Argument& argument);
bool endsWithObject(const AST& ast);
bool isObject(const AST& value);
bool startsWithObject(const AST& ast);
int main();
size_t addEntity();
size_t getNumberOfArguments(const size_t id);
size_t getNumberOfAttributes(const size_t id);
std::set<size_t> filterIdsByArguments(const std::set<size_t>& attributeids,const ArgumentList& arguments);
std::set<size_t> filterIdsByIdentifier(const std::set<size_t>& attributeids,const Identifier& identifier);
std::set<size_t> filterIdsByNames(const std::set<size_t>& attributeids,const std::set<std::string>& names);
std::set<size_t> getAttributeIds(const size_t id);
std::set<size_t> getAttributeIdsByIdentifier(const size_t id,const Identifier& identifier);
std::set<size_t> getAttributeIdsByReference(const size_t id,const Reference& reference);
std::set<size_t> getParents(const size_t id);
std::set<size_t> getReturns(const size_t id);
std::set<std::string> getNames(const size_t id);
std::string ltrim(const std::string value);
std::string rtrim(const std::string value);
std::string trim(const std::string value);
std::string uppercase(const std::string value);
void addEntityName(const size_t id,const std::string name);
void addAttribute(const size_t containerid,const size_t attributeid);
void cmd_define(const AST& ast);
void defineAttributeByName(const size_t containerid,const std::string name);
void dn();
void errorMessage(const std::string value);
void handleCommand(const std::string value);
void prt(std::string value);
void up();
//------------------------------------------------------------------------------

AST parse(const AST& ast) {
	AST a = tokenize(ast);
	a = parseGroupers(a);
	a = parseBinary(a,0);
	a = squash(a);
	return a;
};
AST parseBinary(const AST& ast,const size_t index) {
	if (index >= Characters::BINOPS.size()) {
		return parseNoSpace(ast);
	};
	for (size_t idx = index; idx < Characters::BINOPS.size(); ++idx) {
		for (size_t i = 0; i < ast.size(); ++i) {
			if (
				ast[i].to_string() == Characters::BINOPS[idx] &&
				i > 0 &&
				i < ast.size() - 1 &&
				endsWithObject(AST(ast.begin(),ast.begin() + i)) &&
				startsWithObject(AST(ast.begin() + i + 1,ast.end()))
			) {
				std::vector<AST> args;
				if (i == 1) {
					args.push_back(parseBinary(ast[0],idx));
				} else {
					args.push_back(parseBinary(AST(ast.begin(),ast.begin() + i),idx));
				};
				if (i == ast.size() - 2) {
					args.push_back(parseBinary(ast[i + 1],idx));
				} else {
					args.push_back(parseBinary(AST(ast.begin() + i + 1,ast.end()),idx));
				};
				return parseNoSpace(AST(
					BINARY,
					args,
					{ast[i].to_string()}
				));
			};
		};
	};
	return parseNoSpace(ast);
};
AST parseGroupers(const AST& tokens) {
	AST arguments = tokens;
	AST arguments2;

	bool found = true;
	size_t start,end;
	std::string start_c,end_c;
	while (found) {
		found = false;
		for (size_t i = 0; i < arguments.size(); ++i) {
			if (Characters::isOpenGrouper(arguments[i].to_string())) {
				start = i;
				start_c = arguments[i].to_string();
			} else if (Characters::isCloseGrouper(arguments[i].to_string())) {
				found = true;
				end = i;
				end_c = arguments[i].to_string();
				break;
			};
		};
		if (found) {
			arguments2.insert(
				arguments2.end(),
				arguments.begin(),
				arguments.begin() + start
			);
			if (start + 1 == end) {
				arguments2.push_back(AST(
					GROUPER,{},{start_c,end_c}
				));
			} else {
				arguments2.push_back(AST(
					GROUPER,{
						parse(AST(
							arguments.begin() + start + 1,
							arguments.begin() + end
						))
					},{
						start_c,end_c
					}
				));
			};
			arguments2.insert(
				arguments2.end(),
				arguments.begin() + end + 1,
				arguments.end()
			);
			arguments.clear();
			arguments.insert(
				arguments.end(),
				arguments2.begin(),
				arguments2.end()
			);
			arguments2.clear();
		};
	};
	return AST(arguments);
};
AST parseNoSpace(const AST& ast) {
	AST a;
	std::vector<AST> args;
	switch (ast.type) {
		case GROUPER:
			if (ast.size() > 0) {
				return AST(
					GROUPER,
					{parseNoSpace(ast.arguments[0])},
					{ast.op[0],ast.op[1]}
				);
			};
			return ast;
		case BINARY:
			if (ast.size() > 2) {
				for (size_t i = 1; i < ast.size(); ++i) {
					if (
						endsWithObject(AST(ast.begin(),ast.begin() + i)) &&
						startsWithObject(AST(ast.begin() + i,ast.end()))
					) {
						if (i == 1) {
							args.push_back(parseNoSpace(ast[0]));
						} else {
							args.push_back(parseNoSpace(AST(ast.begin(),ast.begin() + i)));
						};
						if (i == ast.size() - 1) {
							args.push_back(parseNoSpace(ast[ast.size() - 1]));
						} else {
							args.push_back(parseNoSpace(AST(ast.begin() + i,ast.end())));
						};
						return AST(
							BINARY,
							args,
							{Characters::ARGUMENT_OPERATOR}
						);
					};
				};
			};
			return parseUnary(ast);
	};
	return ast;
};
AST parseUnary(const AST& ast) {
	for (size_t i = 0; i < ast.size(); ++i) {
		if (
			Characters::isLeftUnaryOperator(ast[i].to_string()) &&
			i < ast.size() - 1 &&
			startsWithObject(AST(ast.begin() + i + 1,ast.end()))
		) {
			std::vector<AST> args;
			if (i == ast.size() - 2) {
				args.push_back(parseUnary(ast[i + 1]));
			} else {
				args.push_back(parseUnary(AST(ast.begin() + i + 1,ast.end())));
			};
			return AST(
				LEFT_UNARY,
				args,
				{ast[i].to_string()}
			);
		} else if (
			Characters::isRightUnaryOperator(ast[i].to_string()) &&
			i > 0 &&
			endsWithObject(AST(ast.begin(),ast.begin() + i))
		) {
			std::vector<AST> args;
			if (i == ast.size() - 1) {
				args.push_back(parseUnary(ast[i - 1]));
			} else {
				args.push_back(parseUnary(AST(ast.begin(),ast.begin() + i)));
			};
			return AST(
				RIGHT_UNARY,
				args,
				{ast[i].to_string()}
			);
		};
	};
	return ast;
};
AST squash(const AST& ast) {
	std::vector<AST> args1,args2;
	switch (ast.type) {
		case NONE: return ast;
		case LEFT_UNARY:
		case RIGHT_UNARY:
			return AST(
				ast.type,
				{squash(ast[0])},
				ast.op
			);
		case GROUPER:
			if (ast.size() > 0)
				return AST(
					ast.type,
					{squash(ast[0])},
					ast.op
				);
			return ast;
		case BINARY:
			args1 = {
				squash(ast[0]),
				squash(ast[1])
			};
			if (
				args1[0].type == BINARY &&
				args1[0].op.size() == 1 &&
				args1[0].op[0] == ast.op[0]
			) {
				args2.insert(
					args2.end(),
					args1[0].begin(),
					args1[0].end()
				);
			} else {
				args2.push_back(args1[0]);
			};
			if (
				args1[1].type == BINARY &&
				args1[1].op.size() == 1 &&
				args1[1].op[0] == ast.op[0]
			) {
				args2.insert(
					args2.end(),
					args1[1].begin(),
					args1[1].end()
				);
			} else {
				args2.push_back(args1[1]);
			};
			args1.clear();
			args1.insert(
				args1.end(),
				args2.begin(),
				args2.end()
			);
			return AST(
				BINARY,
				args1,
				ast.op
			);
	};
	return ast;
};
AST tokenize(const AST& ast) {
	std::string str = ast.to_string();
	std::vector<AST> a;
	std::string item = "";
	std::vector<std::string> tokens;
	size_t max_length_token = Characters::tokenMaxLength();
	size_t index = std::string::npos;
	for (size_t i = 0; i < str.length(); ++i) {
		switch (str[i]) {
			case '\t':
			case '\n':
			case ' ':
				if (item.length() > 0)
					a.push_back(AST(item));
				item = "";
				break;
			default:
				for (size_t j = max_length_token; j > 0; --j) {
					tokens = Characters::tokensOfLength(j);
					for (const std::string& token : tokens) {
						if (str.substr(i,j) == token) {
							index = j;
							break;
						};
					};
					if (index != std::string::npos)
						break;
				};
				if (index == std::string::npos)
					item += str[i];
				else {
					if (item.length() > 0)
						a.push_back(AST(item));
					item = "";
					a.push_back(AST(str.substr(i,index)));
					index = std::string::npos;
				};
				break;
		};
	};
	if (item.length() > 0) {
		a.push_back(AST(item));
	};
	if (a.size() == 1) {
		return AST(a[0].to_string());
	};
	return AST(a);
};
bool argumentMatches(const size_t argumentid,const Argument& argument) {
	std::set<std::string> names = getNames(argumentid);
	if (argument.name != *names.begin()) return false;
	if (argument.inherits.size() > 0) {
		std::set<size_t> parents1 = getParents(argumentid);
		std::set<size_t> parents2;
		for (const Reference& reference : argument.inherits) {
			std::set<size_t> ids = getAttributeIdsByReference(argumentid,reference);
			parents2.insert(ids.begin(),ids.end());
		};
		if (!std::includes(parents1.begin(),parents1.end(),parents2.begin(),parents2.end()))
			return false;
	};
	if (argument.returns.size() > 0) {
		std::set<size_t> returns1 = getReturns(argumentid);
		std::set<size_t> returns2;
		for (const Reference& reference : argument.returns) {
			std::set<size_t> ids = getAttributeIdsByReference(argumentid,reference);
			returns2.insert(ids.begin(),ids.end());
		};
		if (!std::includes(returns1.begin(),returns1.end(),returns2.begin(),returns2.end()))
			return false;
	};
	return true;
};
bool endsWithObject(const AST& ast) {
	if (isObject(ast)) return true;
	if (ast.size() == 0) return false;
	return startsWithObject(ast[ast.size() - 1]);
};
bool isObject(const AST& value) {
	std::string str = value.to_string();
	std::smatch match;
	for (const std::string& token : Characters::SPECIAL_TOKENS)
		if (token == str)
			return true;
	return (
		std::regex_match(str,match,Characters::NAME_PATTERN1) && std::regex_search(str,match,Characters::NAME_PATTERN2) ||
		value.type == GROUPER
	);
};
bool startsWithObject(const AST& ast) {
	if (isObject(ast)) return true;
	if (ast.size() == 0) return false;
	return startsWithObject(ast[0]);
};
int main() {
	std::cout << parse(AST("type1: type2? = {} < type3!")).repr() << std::endl;
};
size_t addEntity() {
	size_t max_id = 0;
	for (const auto [ entityid , hasArguments ] : ENTITIES)
		if (entityid > max_id)
			max_id = entityid + 1;
	ENTITIES.emplace_back(max_id,false,false);
	return max_id;
};
size_t getNumberOfArguments(const size_t id) {
	size_t max_v = 0;
	for (const auto& [ parentid , argumentid , index ] : ARGUMENTS)
		if (max_v <= index) max_v = index + 1;
	return max_v;
};
size_t getNumberOfAttributes(const size_t id) {
	size_t max_v = 0;
	for (const auto& [ parentid , attributeid , index ] : ATTRIBUTES)
		if (max_v <= index) max_v = index + 1;
	return max_v;
};
std::set<size_t> filterIdsByArguments(const std::set<size_t>& attributeids,const ArgumentList& arguments) {
	std::set<size_t> attrs = attributeids;
	for (const size_t attributeid : attributeids)
		if (getNumberOfArguments(attributeid) != arguments.size())
			attrs.erase(attributeid);
	std::set<size_t> attrs2 = attrs;
	for (const size_t attr : attrs2) {
		for (size_t i = 0; i < arguments.size(); ++i) {
			if (!argumentMatches(getArgumentId(attr,i),arguments[i])) {
				attr.erase(attr);
				break;
			};
		};
	};
	return attrs;
};
std::set<size_t> filterIdsByIdentifier(const std::set<size_t>& attributeids,const Identifier& identifier) {
	std::set<size_t> attrs = attributeids;
	attrs = filterIdsByNames(attrs,identifer.names);
	if (identifier.hasArguments)
		attrs = filterIdsByArguments(attrs,identifer.arguments);
	return attrs;
};
std::set<size_t> filterIdsByNames(const std::set<size_t>& attributeids,const std::set<std::string>& names) {
	std::set<size_t> attrs = attributeids;
	for (const size_t attributeid : attributeids) {
		for (const std::string name : names) {
			if (ENTITY_NAMES.find(make_tuple(attributeid,name)) == ENTITY_NAMES.end()) {
				attrs.erase(attributeid);
				break;
			};
		};
	};
	return attrs;
};
std::vector<size_t> getAttributeIds(const size_t id) {
	size_t num = getNumberOfAttributes(id);
	std::vector<size_t> attributeids(num);
	for (size_t i = 0; i < num; ++i)
		attributeids[i] = getAttributeIdAt(id,index);
	return attributeids;
};
std::set<size_t> getAttributeIdsByIdentifier(const size_t id,const Identifier& identifier) {
	return filterIdsByIdentifier(getAttributeIds(id),identifier);
};
std::set<size_t> getAttributeIdsByReference(const size_t id,const Reference& reference) {
	std::set<size_t> ids = getAttributeIdsByIdentifier(id,reference[0]);
	if (reference.size() == 1) return ids;
	for (size_t i = 1; i < reference.size(); ++i) {
		std::set<size_t> ids2;
		for (const size_t j : ids)
			for (const size_t idx : getAttributeIdsByIdentifier(j,reference[i]))
				ids2.insert(idx);
		ids = ids2;
	};
	return ids;
};
size_t getNumberOfArguments(const size_t id) {
	for (const auto& [])
};
std::set<size_t> getParents(const size_t id) {
	std::set<size_t> parents;
	for (const auto& [ childid , parentid ] : PARENTS)
		if (id == childid)
			parents.insert(parentid);
	return parents;
};
std::set<size_t> getReturns(const size_t id) {
	std::set<size_t> returns;
	for (const auto& [ entityid : returnid ] : RETURNS)
		if (id == entityid)
			returns.insert(returnid);
	return returns;
};
std::set<std::string> getNames(const size_t id) {
	std::set<std::string> names;
	for (const auto& [ entityid , name ] : ENTITY_NAMES)
		if (entityid == id)
			names.insert(name);
	return names;
};
std::string ltrim(const std::string value) {
	size_t index = 0;
	for (; index < value.length(); ++index) {
		if (!std::isspace(value[index])) break;
	};
	return value.substr(index);
};
std::string rtrim(const std::string value) {
	size_t index = value.length() - 1;
	for (; index >= 0; --index) {
		if (!std::isspace(value[index])) break;
	};
	return value.substr(0,index + 1);
};
std::string trim(const std::string value) {
	return ltrim(rtrim(value));
};
std::string uppercase(const std::string value) {
	std::string result = "";
	for (const char& c : value) {
		result += std::toupper(static_cast<unsigned char>(c));
	};
	return result;
};
void addEntityName(const size_t id,const std::string name) {
	ENTITY_NAMES.emplace_back(id,name);
};
void addAttribute(const size_t containerid,const size_t attributeid) {
	ATTRIBUTES.emplace_back(containerid,attributeid);
};
void cmd_define(const AST& ast) {
	if (ast.type == NONE) {
		defineAttributeByName(CURRENT,ast.to_string());
	} else if (ast.type == BINARY) {
		if (ast.op[0] == Characters::REFERENCE_DELIMITER) {
			if (!isReference(ast)) {
				errorMessage("");
				return;
			};
			std::string name = ast[ast.size() - 1].to_string();
			Reference reference = ASTtoReference(ast);
			if (reference.size() == 2) {
				Identifier identifier = reference[0];
				std::set<size_t> ids = getAttributeIdByIdentifier(CURRENT,identifier);
				if (ids.size() != 1) {
					errorMessage("");
					return;
				};
				defineAttributeByName(*ids.begin(),name);
			} else {
				reference = Reference(reference.begin(),reference.end() - 1);
				std::set<size_t> ids = getAttributeIdsByReference(CURRENT,reference);
				if (ids.size() != 1) {
					errorMessage("");
					return;
				};
				defineAttributeByName(*ids.begin(),name);
			};
		} else if (ast.op[0] == Characters::ARGUMENT_REFERENCE_DELIMITER) {
			
		} else if (ast.op[0] == Characters::INHERIT_OPERATOR) {
			// Define attribute with identifier
		} else if (ast.op[0] == Characters::BEQUEATH_OPERATOR) {
			// Define attribute with identifier
		} else if (ast.op[0] == Characters::INSTANCE_OPERATOR) {

		} else if (ast.op[0] == Characters::EQUALITY_OPERATOR) {
			
		} else if (ast.op[0] == Characters::GENERAL_DELIMITER) {
			
		} else if (ast.op[0] == Characters::ARGUMENT_OPERATOR) {
			
		};
	};
};
void defineAttributeByName(const size_t containerid,const std::string name) {
	if (nameDefined(containerid,name)) return;
	size_t attributeid = addEntity();
	addAttribute(containerid,attributeid);
	addEntityName(attributeid,name);
};
void dn() {
	--itera;
};
void errorMessage(const std::string value) {
	std::cout << "ERROR: " << value << "\n";
};
void handleCommand(const std::string value) {
	std::string command,arguments,line = trim(value);
	size_t index = 0;
	for (; index < line.length(); ++index) {
		if (std::isspace(line[index])) break;
	};
	command = trim(line.substr(0,index));	
	arguments = trim(line.substr(index));
};
void prt(std::string value) {
	std::string result = "";
	for (size_t i = 0; i < itera; ++i) result += "  ";
	std::cout << result + value << std::endl;
};
void up() {
	++itera;
};
//--------------------------------------------------------------------