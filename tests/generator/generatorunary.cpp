/*
Copyright libCellML Contributors

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

 http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

#include "test_utils.h"

#include "gtest/gtest.h"

#include <libcellml>

// Unary min/max tests.

namespace {

static void expectUnaryMinMaxExample(const std::string &example, bool needMaxFunction)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/cellml_unary_min_max/" + example + ".cellml"));

    EXPECT_EQ(size_t(0), parser->issueCount());

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto analyserModel = analyser->analyserModel();

    EXPECT_FALSE(analyserModel->needMinFunction());
    EXPECT_EQ(needMaxFunction, analyserModel->needMaxFunction());

    auto generator = libcellml::Generator::create();
    auto profile = libcellml::GeneratorProfile::create();

    profile->setInterfaceFileNameString(example + ".h");

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_min_max/" + example + ".h", generator->interfaceCode(analyserModel, profile));
    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_min_max/" + example + ".c", generator->implementationCode(analyserModel, profile));

    profile = libcellml::GeneratorProfile::create(libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_min_max/" + example + ".py", generator->implementationCode(analyserModel, profile));
}

} // namespace

TEST(GeneratorUnary, unaryMinMaxExample01)
{
    // algebraicVariables[0] = min(voi);

    expectUnaryMinMaxExample("example_01", false);
}

TEST(GeneratorUnary, unaryMinMaxExample02)
{
    // algebraicVariables[0] = max(voi);

    expectUnaryMinMaxExample("example_02", false);
}

TEST(GeneratorUnary, unaryMinMaxExample03)
{
    // computedConstants[0] = 2.0*min(constants[1]+constants[0]);

    expectUnaryMinMaxExample("example_03", false);
}

TEST(GeneratorUnary, unaryMinMaxExample04)
{
    // computedConstants[0] = 2.0*max(constants[1]+constants[0]);

    expectUnaryMinMaxExample("example_04", false);
}

TEST(GeneratorUnary, unaryMinMaxExample05)
{
    // algebraicVariables[0] = max(min(voi), constants[0]);

    expectUnaryMinMaxExample("example_05", true);
}

// Unary minus tests.

TEST(GeneratorUnaryMinus, example01)
{
    // rates[0] = -(-1.0); where -1.0 is a negative number, i.e. rates[0] = 1.0;
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_01.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = 1.0;\n") != std::string::npos);
}

TEST(GeneratorUnaryMinus, example02)
{
    // rates[0] = --2.0*constants[0];
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_02.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = -(-2.0*constants[0]);\n") != std::string::npos);
}

TEST(GeneratorUnaryMinus, example03)
{
    // rates[0] = --constants[1]/constants[0];
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_03.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = -(-constants[1]/constants[0]);\n") != std::string::npos);
}

TEST(GeneratorUnaryMinus, example04)
{
    // rates[0] = -(-1.0); where -1.0 is a unary minus applied to 1.0, i.e. rates[0] = 1.0;
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_04.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = 1.0;\n") != std::string::npos);
}

TEST(GeneratorUnaryMinus, example05)
{
    // rates[0] = -(-constants[1]+constants[0]);
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_05.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = -(-constants[1]+constants[0]);\n") != std::string::npos);
}

TEST(GeneratorUnaryMinus, example06)
{
    // rates[0] = -pow(-constants[1], constants[0]);
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_06.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = -pow(-constants[1], constants[0]);\n") != std::string::npos);
}

TEST(GeneratorUnaryMinus, example07)
{
    // rates[0] = constants[1]-(-constants[0]), i.e. rates[0] = constants[1]+constants[0];
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_07.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = constants[1]+constants[0];\n") != std::string::npos);
}

TEST(GeneratorUnaryPlus, operandWithParentheses)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_plus/model.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();
    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[0] = voi*(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[1] = voi-(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[2] = voi/(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[3] = ((voi > 5.5) || constants[0]) && constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[4] = (voi > 5.5)*constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[5] = (voi+constants[0])*voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[6] = voi/(voi*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[7] = voi+(voi > 5.5);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[8] = -(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[9] = -voi*constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[10] = voi+constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[11] = pow(constants[0], 1.0/(voi+constants[0]));\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[12] = constants[0] || ((voi > 5.5) && constants[0]);\n"));

    implementationCode = generator->implementationCode(analyser->analyserModel(), libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[0] = voi*(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[1] = voi-(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[2] = voi/(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[3] = and_func(or_func(gt_func(voi, 5.5), constants[0]), constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[4] = gt_func(voi, 5.5)*constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[5] = (voi+constants[0])*voi\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[6] = voi/(voi*constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[7] = voi+gt_func(voi, 5.5)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[8] = -(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[9] = -voi*constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[10] = voi+constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[11] = pow(constants[0], 1.0/(voi+constants[0]))\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[12] = or_func(constants[0], and_func(gt_func(voi, 5.5), constants[0]))\n"));
}

TEST(GeneratorUnary, unaryMinusDoubleNegation)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/cellml_unary_minus_double_negation/model.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto analyserModel = analyser->analyserModel();
    auto generator = libcellml::Generator::create();

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_double_negation/model.h", generator->interfaceCode(analyserModel));
    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_double_negation/model.c", generator->implementationCode(analyserModel));

    auto profile = libcellml::GeneratorProfile::create(libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_double_negation/model.py", generator->implementationCode(analyserModel, profile));

    profile = libcellml::GeneratorProfile::create();

    profile->setHasPowerOperator(true);
    profile->setPowerString("^");

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_double_negation/model_power.out", generator->implementationCode(analyserModel, profile));

    profile->setHasNotOperator(false);
    profile->setNotString("not");

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_double_negation/model_power_not.out", generator->implementationCode(analyserModel, profile));
}

TEST(GeneratorUnary, unaryMinusNegativeNumberOperand)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/cellml_unary_minus_negative_number_operand/model.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto analyserModel = analyser->analyserModel();
    auto generator = libcellml::Generator::create();

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_negative_number_operand/model.h", generator->interfaceCode(analyserModel));
    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_negative_number_operand/model.c", generator->implementationCode(analyserModel));

    auto profile = libcellml::GeneratorProfile::create(libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_negative_number_operand/model.py", generator->implementationCode(analyserModel, profile));

    // A profile with a minus string other than "-", but where a negative number still starts with "-".

    profile = libcellml::GeneratorProfile::create();

    profile->setMinusString(" - ");

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus_negative_number_operand/model.out", generator->implementationCode(analyserModel, profile));
}
