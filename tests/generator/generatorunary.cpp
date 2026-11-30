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

TEST(GeneratorUnaryMinus, doubleNegation)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/double_negation/model.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();
    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[0] = constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[1] = -constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[2] = -3.0;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[3] = pow(!constants[0], 1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[0] = voi+constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[1] = voi-constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[2] = voi+constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[3] = voi-constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[4] = voi+3.0;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[5] = voi-3.0;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[6] = voi+(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[7] = voi+(voi-constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[8] = voi+voi*constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[9] = voi+(voi > 5.5);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[10] = voi*(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[11] = voi/(voi*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[12] = (voi-constants[0])*voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[13] = voi-(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[14] = -(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[15] = !(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[16] = (voi > 5.5) && constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[17] = constants[0]-voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[18] = voi+((voi > 5.5) && constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[19] = voi+((voi > 5.5)?constants[0]:1.0);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[20] = voi+(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[21] = voi+voi*constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[22] = voi*(voi*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[23] = voi*(voi/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[24] = voi < (voi > 5.5);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[25] = (voi > 5.5)?constants[0]:1.0;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[26] = voi+constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[27] = sin(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[28] = pow(voi+constants[0], voi*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[29] = sqrt(voi+constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[30] = pow(voi+constants[0], 1.0/(voi*constants[0]));\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[31] = voi*((voi > 5.5) && constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[32] = voi*!constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[33] = voi*pow(voi, constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[34] = voi*pow(voi, 1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[35] = voi*((voi > 5.5)?constants[0]:1.0);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[36] = voi+(voi-constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[37] = (voi > 5.5) < constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[38] = ((voi > 5.5) && constants[0]) < constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[39] = ((voi > 5.5)?constants[0]:1.0) < constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[40] = voi+constants[0] < voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[41] = voi < ((voi > 5.5) && constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[42] = voi < ((voi > 5.5)?constants[0]:1.0);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[43] = voi < voi*constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[44] = pow(!constants[0], voi);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[45] = pow(pow(voi, constants[0]), voi);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[46] = pow(pow(voi, 1.0/constants[0]), voi);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[47] = pow(sin(voi), voi);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[48] = pow(pow(voi, constants[0]), 1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[49] = pow(pow(voi, 1.0/constants[0]), 1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[50] = pow(sin(voi), 1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[51] = (voi > 5.5)?((voi > 5.5)?constants[0]:1.0):2.0;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[52] = ((voi > 5.5)?1.0:0.0)?constants[0]:2.0;\n"));

    implementationCode = generator->implementationCode(analyser->analyserModel(), libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_NE(std::string::npos, implementationCode.find("computed_constants[0] = constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computed_constants[1] = -constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computed_constants[2] = -3.0\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computed_constants[3] = pow(not_func(constants[0]), 1.0/constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[0] = voi+constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[1] = voi-constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[2] = voi+constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[3] = voi-constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[4] = voi+3.0\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[5] = voi-3.0\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[6] = voi+(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[7] = voi+(voi-constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[8] = voi+voi*constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[9] = voi+gt_func(voi, 5.5)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[10] = voi*(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[11] = voi/(voi*constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[12] = (voi-constants[0])*voi\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[13] = voi-(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[14] = -(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[15] = not_func(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[16] = and_func(gt_func(voi, 5.5), constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[17] = constants[0]-voi\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[18] = voi+and_func(gt_func(voi, 5.5), constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[19] = voi+(constants[0] if gt_func(voi, 5.5) else 1.0)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[20] = voi+(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[21] = voi+voi*constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[22] = voi*(voi*constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[23] = voi*(voi/constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[24] = lt_func(voi, gt_func(voi, 5.5))\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[25] = constants[0] if gt_func(voi, 5.5) else 1.0\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[26] = voi+constants[0]\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[27] = sin(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[28] = pow(voi+constants[0], voi*constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[29] = sqrt(voi+constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[30] = pow(voi+constants[0], 1.0/(voi*constants[0]))\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[31] = voi*and_func(gt_func(voi, 5.5), constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[32] = voi*not_func(constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[33] = voi*pow(voi, constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[34] = voi*pow(voi, 1.0/constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[35] = voi*(constants[0] if gt_func(voi, 5.5) else 1.0)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[36] = voi+(voi-constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[37] = lt_func(gt_func(voi, 5.5), constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[38] = lt_func(and_func(gt_func(voi, 5.5), constants[0]), constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[39] = lt_func(constants[0] if gt_func(voi, 5.5) else 1.0, constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[40] = lt_func(voi+constants[0], voi)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[41] = lt_func(voi, and_func(gt_func(voi, 5.5), constants[0]))\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[42] = lt_func(voi, constants[0] if gt_func(voi, 5.5) else 1.0)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[43] = lt_func(voi, voi*constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[44] = pow(not_func(constants[0]), voi)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[45] = pow(pow(voi, constants[0]), voi)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[46] = pow(pow(voi, 1.0/constants[0]), voi)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[47] = pow(sin(voi), voi)\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[48] = pow(pow(voi, constants[0]), 1.0/constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[49] = pow(pow(voi, 1.0/constants[0]), 1.0/constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[50] = pow(sin(voi), 1.0/constants[0])\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[51] = (constants[0] if gt_func(voi, 5.5) else 1.0) if gt_func(voi, 5.5) else 2.0\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraic_variables[52] = constants[0] if (1.0 if gt_func(voi, 5.5) else 0.0) else 2.0\n"));

    auto profile = libcellml::GeneratorProfile::create();

    profile->setHasPowerOperator(true);
    profile->setPowerString("^");

    implementationCode = generator->implementationCode(analyser->analyserModel(), profile);

    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[3] = (!constants[0])^(1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[28] = (voi+constants[0])^(voi*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[30] = (voi+constants[0])^(1.0/(voi*constants[0]));\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[33] = voi*voi^constants[0];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[34] = voi*voi^(1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[44] = (!constants[0])^voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[45] = (voi^constants[0])^voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[46] = (voi^(1.0/constants[0]))^voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[47] = sin(voi)^voi;\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[48] = (voi^constants[0])^(1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[49] = (voi^(1.0/constants[0]))^(1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[50] = sin(voi)^(1.0/constants[0]);\n"));

    profile->setHasNotOperator(false);
    profile->setNotString("not");

    implementationCode = generator->implementationCode(analyser->analyserModel(), profile);

    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[3] = not(constants[0])^(1.0/constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[44] = not(constants[0])^voi;\n"));
}

TEST(GeneratorUnaryMinus, negativeNumberOperand)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/unary_minus/negative_number_operand.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();
    auto implementationCode = generator->implementationCode(analyser->analyserModel());

    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[0] = -(-2.0*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[0] = voi-(-2.0*constants[0]);\n"));

    // A profile with a minus string other than "-", but where a negative number still starts with "-".

    auto profile = libcellml::GeneratorProfile::create();

    profile->setMinusString(" - ");

    implementationCode = generator->implementationCode(analyser->analyserModel(), profile);

    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[0] =  - (-2.0*constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("algebraicVariables[0] = voi - (-2.0*constants[0]);\n"));
}
