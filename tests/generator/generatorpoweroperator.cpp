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

TEST(GeneratorPowerOperator, operandsWithParentheses)
{
    auto parser = libcellml::Parser::create();
    auto model = parser->parseModel(fileContents("generator/power_operator/model.cellml"));

    EXPECT_NE(nullptr, model);

    auto analyser = libcellml::Analyser::create();

    analyser->analyseModel(model);

    EXPECT_EQ(size_t(0), analyser->issueCount());

    auto generator = libcellml::Generator::create();
    auto profile = libcellml::GeneratorProfile::create();

    profile->setPowerString("^");
    profile->setHasPowerOperator(true);

    auto implementationCode = generator->implementationCode(analyser->analyserModel(), profile);

    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[0] = constants[2]^(constants[1]-constants[0]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[1] = (constants[2]-constants[0])^constants[1];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[2] = constants[2]^(-constants[1]);\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[3] = (-constants[2])^constants[1];\n"));
    EXPECT_NE(std::string::npos, implementationCode.find("computedConstants[4] = (constants[2]-constants[0])^(constants[1]-constants[0]);\n"));
}
