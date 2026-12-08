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

// Unary minus tests.

namespace {

static void expectUnaryMinusExample(const std::string &example)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/cellml_unary_minus/" + example + ".cellml"));

    EXPECT_EQ(size_t(0), parser->issueCount());

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto analyserModel = analyser->analyserModel();
    auto generator = libcellml::Generator::create();
    auto profile = libcellml::GeneratorProfile::create();

    profile->setInterfaceFileNameString(example + ".h");

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus/" + example + ".h", generator->interfaceCode(analyserModel, profile));
    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus/" + example + ".c", generator->implementationCode(analyserModel, profile));

    profile = libcellml::GeneratorProfile::create(libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_minus/" + example + ".py", generator->implementationCode(analyserModel, profile));
}

} // namespace

TEST(GeneratorUnary, unaryMinusExample01)
{
    // rates[0] = --1.0;

    expectUnaryMinusExample("example_01");
}

TEST(GeneratorUnary, unaryMinusExample02)
{
    // rates[0] = --2.0*constants[0];

    expectUnaryMinusExample("example_02");
}

TEST(GeneratorUnary, unaryMinusExample03)
{
    // rates[0] = --constants[1]/constants[0];

    expectUnaryMinusExample("example_03");
}

TEST(GeneratorUnary, unaryMinusExample04)
{
    // rates[0] = -(-1.0);

    expectUnaryMinusExample("example_04");
}

TEST(GeneratorUnary, unaryMinusExample05)
{
    // rates[0] = -(-constants[1]+constants[0]);

    expectUnaryMinusExample("example_05");
}

TEST(GeneratorUnary, unaryMinusExample06)
{
    // rates[0] = -pow(-constants[1], constants[0]);

    expectUnaryMinusExample("example_06");
}

TEST(GeneratorUnary, unaryMinusExample07)
{
    // rates[0] = constants[1]-(-constants[0]);

    expectUnaryMinusExample("example_07");
}

// Unary plus tests.

TEST(GeneratorUnary, unaryPlusOperandWithParentheses)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/cellml_unary_plus/model.cellml"));

    EXPECT_EQ(size_t(0), parser->issueCount());

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto analyserModel = analyser->analyserModel();
    auto generator = libcellml::Generator::create();

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_plus/model.h", generator->interfaceCode(analyserModel));
    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_plus/model.c", generator->implementationCode(analyserModel));

    auto profile = libcellml::GeneratorProfile::create(libcellml::GeneratorProfile::Profile::PYTHON);

    EXPECT_EQ_FILE_CONTENTS("generator/cellml_unary_plus/model.py", generator->implementationCode(analyserModel, profile));
}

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
