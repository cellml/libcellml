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

namespace {

std::string implementationCode(const std::string &fileName, bool needMaxFunction)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents(fileName));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto analyserModel = analyser->analyserModel();

    EXPECT_FALSE(analyserModel->needMinFunction());
    EXPECT_EQ(needMaxFunction, analyserModel->needMaxFunction());

    return libcellml::Generator::create()->implementationCode(analyserModel);
}

} // namespace

// Test cases for the generator of unary min and max functions.

TEST(GeneratorUnaryMinMax, example01)
{
    // algebraicVariables[0] = min(voi);

    auto code = implementationCode("generator/unary_min_max/example_01.cellml", false);

    EXPECT_TRUE(code.find("algebraicVariables[0] = voi;\n") != std::string::npos);
}

TEST(GeneratorUnaryMinMax, example02)
{
    // algebraicVariables[0] = max(voi);

    auto code = implementationCode("generator/unary_min_max/example_02.cellml", false);

    EXPECT_TRUE(code.find("algebraicVariables[0] = voi;\n") != std::string::npos);
}

TEST(GeneratorUnaryMinMax, example03)
{
    // computedConstants[0] = 2.0*min(constants[1]+constants[0]);

    auto code = implementationCode("generator/unary_min_max/example_03.cellml", false);

    EXPECT_TRUE(code.find("computedConstants[0] = 2.0*(constants[1]+constants[0]);\n") != std::string::npos);
}

TEST(GeneratorUnaryMinMax, example04)
{
    // computedConstants[0] = 2.0*max(constants[1]+constants[0]);

    auto code = implementationCode("generator/unary_min_max/example_04.cellml", false);

    EXPECT_TRUE(code.find("computedConstants[0] = 2.0*(constants[1]+constants[0]);\n") != std::string::npos);
}

TEST(GeneratorUnaryMinMax, example05)
{
    // algebraicVariables[0] = max(min(voi), constants[0]);

    auto code = implementationCode("generator/unary_min_max/example_05.cellml", true);

    EXPECT_TRUE(code.find("algebraicVariables[0] = max(voi, constants[0]);\n") != std::string::npos);
}

// Test cases for the generator of unary minus functions.

TEST(GeneratorUnaryMinus, example01)
{
    // rates[0] = --1.0;
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_01.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = -(-1.0);\n") != std::string::npos);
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
    // rates[0] = -(-1.0);
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_04.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = -(-1.0);\n") != std::string::npos);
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
    // rates[0] = constants[1]-(-constants[0]);
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/example_07.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();
    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();

    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_TRUE(implementationCode.find("rates[0] = constants[1]-(-constants[0]);\n") != std::string::npos);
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
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[10] = voi-(-constants[0]);\n"));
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
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[10] = voi-(-constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[11] = pow(constants[0], 1.0/(voi+constants[0]))\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[12] = or_func(constants[0], and_func(gt_func(voi, 5.5), constants[0]))\n"));
}
