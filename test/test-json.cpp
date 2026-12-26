#include <iostream>
#include <cassert>
#include "../src/JSON_Parcer.hpp"

using namespace JSON;

static JSON_Parser parser;


void run_json_different_parsing_types_test() 
{
    JsonValue json_file = parser.parse("test.json");
    std::string name = json_file["meta"]["name"].get_as<std::string>();
    assert(name == "test-file");
    std::cout << name << "\n";

    std::string json_str = "{\"name\":\"abcd\",\"solid\":true,\"counter\":1000}";
    JsonValue json_from_str = parser.parse(json_str);

    name = json_from_str["name"].get_as<std::string>();
    bool solid = json_from_str["solid"].get_as<bool>();
    int counter = (int)json_from_str["counter"].get_as<double>();

    assert(name == "abcd");
    assert(solid == true);
    assert(counter == 1000);
    std::cout << name << " " << solid << " " << counter << "\n";
    
    std::cout << "\nDIFFERENT PARSING TYPES PASSED\n\n";
}


void run_json_conversion_test()
{
    JsonValue json = parser.parse("test.json");
    // --- META ---
    
    std::string name = json["meta"]["name"].get_as<std::string>();
    int version = (int)json["meta"]["version"].get_as<double>();
    bool valid = json["meta"]["valid"].get_as<bool>();

    assert(name == "test-file");
    assert(version == 1);
    assert(valid == 1);
    std::cout << name << " " << version << " " << valid << "\n";


    // --- ITEMS ---
    int firstId = (int)json["items"][0]["id"].get_as<double>();
    std::string tag1 = json["items"][0]["tags"][1].get_as<std::string>();
    double y = json["items"][0]["data"]["y"].get_as<double>();

    assert(firstId == 10);
    assert(tag1 == "b");
    assert(y == 3.14);

    std::cout << firstId << " " << tag1 << " " << y << "\n";


    // --- EMPTY STRUCTURES ---
    // Should not crash
    auto& emptyObj = json["emptyObj"];
    auto& emptyArr = json["emptyArr"];

    std::cout << "emptyObj " << emptyObj.to_string() << ", emptyArr " << emptyArr.to_string() << "\n"; 
    std::cout << "Empty structures OK\n";


    // --- FLAGS ARRAY ---
    bool f0 = json["flags"][0].get_as<bool>();
    bool f1 = json["flags"][1].get_as<bool>();

    assert(f0 == 1);
    assert(f1 == 0);
    std::cout << f0 << " " << f1 << "\n";


    // --- NEGATIVE NUMBER ---
    int x = (int)json["items"][0]["data"]["x"].get_as<double>();
    
    assert(x == -5);
    std::cout << x << "\n";

    std::cout << "\nCONVERSION TESTS PASSED\n\n";

}

void run_json_to_string()
{
    JsonValue json = parser.parse("test.json");

    auto& meta = json["meta"];
    auto& mixed = json["mixed"];

    int intt = (int)json["items"][0]["id"].get_as<double>();
    std::string str = json["items"][0]["tags"][1].get_as<std::string>();
    bool booll = json["flags"][0].get_as<bool>();
    
    // --- VALUES ---
    assert(intt == 10);
    std::cout << intt << "\n";
    assert(str == "b");
    std::cout << str << "\n";
    assert(booll == true);
    std::cout << booll << "\n";

    // --- OBJECTS / ARRAYS ---
    std::string meta_str = meta.to_string();
    assert(meta_str ==
        "{\"name\":\"test-file\",\"unused\":null,\"valid\":true,\"version\":1.000000}");
    std::cout << "meta: " << meta_str << "\n";
    
    std::string mixed_str = mixed.to_string();
    assert(mixed_str ==
        "[1.000000,\"a\",false,null,{\"k\":5.000000}]");
    std::cout << "mixed: " << mixed_str << "\n";
    

    std::cout << "\nTO_STRING TESTS PASSED\n\n";
}

void run_json_parsing_escape_sequences()
{
    JsonValue json = parser.parse(R"({ "value":"\"quotes\"" })");

    std::string quoutes = json["value"].get_as<std::string>();

    assert(quoutes == "\"quotes\"");
    std::cout << quoutes << "\n";


    json = parser.parse(R"({ "value":"new\nline" })");

    std::string new_line = json["value"].get_as<std::string>();

    assert(new_line == "new\nline");
    std::cout << new_line << "\n";


    json = parser.parse(R"({ "value":"\rrbackspacee\b\ttab\fFFF" })");

    std::string escapes = json["value"].get_as<std::string>();

    assert(escapes == "\rrbackspacee\b\ttab\fFFF");
    std::cout << escapes << "\n";
    
    std::cout << "\nESCAPE SEQUENCES TESTS PASSED\n\n";
}

//NOT HANDLED YET
void run_json_unicode()
{
    JsonValue json = parser.parse(R"({ "value":"" })");

    std::string quoutes = json["value"].get_as<std::string>();


    std::cout << "\nUNICODE TESTS PASSED\n\n";
}

int main() 
{
    run_json_different_parsing_types_test();
    run_json_conversion_test();
    run_json_to_string();
    run_json_parsing_escape_sequences();

    std::cout << "\nALL TESTS PASSED\n";
}

