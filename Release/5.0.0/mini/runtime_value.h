#pragma once
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <sstream>
#include <cmath>
#include <stdexcept>
using namespace std;

// Forward declaration
struct Stmt;
struct Expr;
class Environment;

enum class ValueType {
    NUMBER, STRING, BOOL, NULL_VAL,
    ARRAY, OBJECT, FUNCTION, CLASS, INSTANCE
};

struct RuntimeValue {
    ValueType type;
    double numberValue;
    string stringValue;
    bool boolValue;
    vector<RuntimeValue> arrayValue;
    vector<pair<string, RuntimeValue>> objectValue;
    
    struct FunctionData {
        string name;
        vector<string> params;
        vector<Expr*> defaultExprs;
        vector<Stmt*> body;
        Environment* closure;
        bool hasBlockBody;
        Expr* exprBody;
        bool isBuiltin;
        function<RuntimeValue(vector<RuntimeValue>)> builtinFn;
    } functionData;
    
    struct ClassData {
        string name;
        string parentName;
        map<string, RuntimeValue> methods;
        map<string, RuntimeValue> staticMethods;
        RuntimeValue* parentClass;
    } classData;
    
    struct InstanceData {
        RuntimeValue* classRef;
        map<string, RuntimeValue> fields;
    } instanceData;
    
    RuntimeValue() : type(ValueType::NULL_VAL), numberValue(0), boolValue(false) {
        functionData.closure = nullptr;
        functionData.hasBlockBody = false;
        functionData.exprBody = nullptr;
        functionData.isBuiltin = false;
        classData.parentClass = nullptr;
        instanceData.classRef = nullptr;
    }
    
    static RuntimeValue makeNumber(double v) {
        RuntimeValue val; val.type = ValueType::NUMBER; val.numberValue = v; return val;
    }
    static RuntimeValue makeString(const string& v) {
        RuntimeValue val; val.type = ValueType::STRING; val.stringValue = v; return val;
    }
    static RuntimeValue makeBool(bool v) {
        RuntimeValue val; val.type = ValueType::BOOL; val.boolValue = v; return val;
    }
    static RuntimeValue makeNull() {
        return RuntimeValue();
    }
    static RuntimeValue makeArray(const vector<RuntimeValue>& v) {
        RuntimeValue val; val.type = ValueType::ARRAY; val.arrayValue = v; return val;
    }
    static RuntimeValue makeObject(const vector<pair<string, RuntimeValue>>& v) {
        RuntimeValue val; val.type = ValueType::OBJECT; val.objectValue = v; return val;
    }
    
    string toString() const {
        switch (type) {
            case ValueType::NUMBER: {
                if (numberValue == (long long)numberValue && std::fabs(numberValue) < 1e15)
                    return to_string((long long)numberValue);
                ostringstream oss;
                oss << numberValue;
                return oss.str();
            }
            case ValueType::STRING: return stringValue;
            case ValueType::BOOL: return boolValue ? "true" : "false";
            case ValueType::NULL_VAL: return "null";
            case ValueType::ARRAY: {
                string result = "[";
                for (size_t i = 0; i < arrayValue.size(); i++) {
                    if (i > 0) result += ", ";
                    result += arrayValue[i].toString();
                }
                result += "]";
                return result;
            }
            case ValueType::OBJECT: {
                string result = "{";
                for (size_t i = 0; i < objectValue.size(); i++) {
                    if (i > 0) result += ", ";
                    result += objectValue[i].first + ": " + objectValue[i].second.toString();
                }
                result += "}";
                return result;
            }
            case ValueType::FUNCTION: return "<function " + functionData.name + ">";
            case ValueType::CLASS: return "<class " + classData.name + ">";
            case ValueType::INSTANCE: {
                if (!instanceData.classRef) return "<unknown instance>";
                return "<" + instanceData.classRef->classData.name + " instance>";
            }
        }
        return "null";
    }
    
    bool isTruthy() const {
        switch (type) {
            case ValueType::NULL_VAL: return false;
            case ValueType::BOOL: return boolValue;
            case ValueType::NUMBER: return numberValue != 0;
            case ValueType::STRING: return !stringValue.empty();
            default: return true;
        }
    }
    
    bool isEqual(const RuntimeValue& other) const {
        if (type != other.type) return false;
        switch (type) {
            case ValueType::NUMBER: return numberValue == other.numberValue;
            case ValueType::STRING: return stringValue == other.stringValue;
            case ValueType::BOOL: return boolValue == other.boolValue;
            case ValueType::NULL_VAL: return true;
            case ValueType::ARRAY: return this == &other;
            case ValueType::OBJECT: return this == &other;
            default: return this == &other;
        }
    }
    
    RuntimeValue getProperty(const string& name) const {
        if (type == ValueType::OBJECT) {
            for (size_t i = 0; i < objectValue.size(); i++) {
                if (objectValue[i].first == name) return objectValue[i].second;
            }
            throw runtime_error("Property not found: " + name);
        }
        if (type == ValueType::INSTANCE) {
            auto it = instanceData.fields.find(name);
            if (it != instanceData.fields.end()) return it->second;
            auto& methods = instanceData.classRef->classData.methods;
            auto mit = methods.find(name);
            if (mit != methods.end()) return mit->second;
            throw runtime_error("Property not found: " + name);
        }
        throw runtime_error("Cannot access property on this type");
    }
    
    void setProperty(const string& name, const RuntimeValue& value) {
        if (type == ValueType::INSTANCE) {
            instanceData.fields[name] = value;
            return;
        }
        if (type == ValueType::OBJECT) {
            for (size_t i = 0; i < objectValue.size(); i++) {
                if (objectValue[i].first == name) { objectValue[i].second = value; return; }
            }
            objectValue.push_back({name, value});
            return;
        }
        throw runtime_error("Cannot set property on this type");
    }
    
    RuntimeValue getIndex(const RuntimeValue& index) const {
        if (type == ValueType::ARRAY) {
            if (index.type != ValueType::NUMBER) {
                throw runtime_error("Array index must be a number");
            }
            int i = (int)index.numberValue;
            if (i < 0 || i >= (int)arrayValue.size()) {
                throw runtime_error("Index out of bounds");
            }
            return arrayValue[i];
        }
        if (type == ValueType::OBJECT) {
            string key = index.toString();
            for (size_t i = 0; i < objectValue.size(); i++) {
                if (objectValue[i].first == key) return objectValue[i].second;
            }
            throw runtime_error("Key not found: " + key);
        }
        throw runtime_error("Cannot index this type");
    }
    
    void setIndex(const RuntimeValue& index, const RuntimeValue& value) {
        if (type == ValueType::ARRAY) {
            if (index.type != ValueType::NUMBER) {
                throw runtime_error("Array index must be a number");
            }
            int i = (int)index.numberValue;
            if (i < 0 || i >= (int)arrayValue.size()) {
                throw runtime_error("Index out of bounds");
            }
            arrayValue[i] = value;
            return;
        }
        throw runtime_error("Cannot index-assign this type");
    }
    
};
