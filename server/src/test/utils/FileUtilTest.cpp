/*
 * -------------------------------------------------------------------------
 * This file is part of the MindStudio project.
 * Copyright (c) 2025 Huawei Technologies Co.,Ltd.
 *
 * MindStudio is licensed under Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan PSL v2.
 * You may obtain a copy of Mulan PSL v2 at:
 *
 *          http://license.coscl.org.cn/MulanPSL2
 *
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PSL v2 for more details.
 * -------------------------------------------------------------------------
 */

#include <gtest/gtest.h>
#include "FileUtil.h"
#include "IdBuilder.h"
#include "../TestSuit.h"
#include "JsonUtil.h"

using namespace Dic;

class FileUtilTest : public  TestSuit {
};

TEST_F(TestSuit, BasicAssertions)
{
#ifdef _WIN32
    EXPECT_EQ(FileUtil::SplicePath("a", "b"), "a\\b");
    EXPECT_EQ(FileUtil::SplicePath("a", "b", "c"), "a\\b\\c");
#else
    EXPECT_EQ(FileUtil::SplicePath("a", "b"), "a/b");
#endif
}

TEST(TestUtil, testGetDouble)
{
    json_t json;
    rapidjson::Document d;
    d.Parse("{\n"
            "        \"ph\": \"X\",\n"
            "        \"name\": \"contiguous_d_Reshape\",\n"
            "        \"pid\": 768209,\n"
            "        \"tid\": 768209,\n"
            "        \"ts\": \"1699579270364817.47\",\n"
            "        \"dur\": \"169.33\",\n"
            "        \"cat\": \"cpu_op\",\n"
            "        \"args\": {}\n"
            "}");
    d.GetAllocator();
    double ts = JsonUtil::GetDouble(d, "ts");
    double dur = JsonUtil::GetDouble(d, "dur");
    EXPECT_EQ(ts, 1699579270364817.47);
    EXPECT_EQ(dur, 169.33);
}

TEST(TestUtil, TestSplitToRankList)
{
    std::vector<std::pair<std::string, std::string>> fileList;
    std::pair<std::string, std::string> pair1;
    pair1.first = "1";
    pair1.second = TestSuit::GetSrcTestPath() + "test_data/test_rank_1/ASCEND_PROFILER_OUTPUT/trace_view.json";
    fileList.push_back(pair1);
    std::pair<std::string, std::string> pair2;
    pair1.first = "0";
    pair1.second = TestSuit::GetSrcTestPath() + "test_data/test_rank_0/ASCEND_PROFILER_OUTPUT/trace_view.json";
    fileList.push_back(pair2);
    std::map<std::string, std::vector<std::string>> result = FileUtil::SplitToRankList(fileList);
    EXPECT_EQ(result.size(), 2);
}

TEST(TestUtil, TestGetRankIdFromFile)
{
    std::string rank = FileUtil::GetRankIdFromFile(
            TestSuit::GetSrcTestPath() + "test_data/test_rank_1/ASCEND_PROFILER_OUTPUT/trace_view.json");
    EXPECT_EQ(rank, "1");
}

TEST(TestUtil, TestGetRankIdFromPath)
{
    std::string rank = FileUtil::GetRankIdFromPath(
            TestSuit::GetSrcTestPath() + "test_data/test_rank_1/ASCEND_PROFILER_OUTPUT/trace_view.json");
    bool result = FileUtil::CheckFilePath(
            TestSuit::GetSrcTestPath() + "test_data/test_rank_1/ASCEND_PROFILER_OUTPUT/trace_view.json");
    EXPECT_EQ(rank, "test_rank_1");
    EXPECT_EQ(result, true);
}

TEST(TestUtil, TestGetDbPath)
{
#ifdef _WIN32
    std::string fileId = FileUtil::GetDbPath(
            TestSuit::GetSrcTestPath() + "test_data\\test_rank_1\\ASCEND_PROFILER_OUTPUT\\trace_view.json", "1");
    EXPECT_EQ(fileId,
            TestSuit::GetSrcTestPath() + "test_data\\test_rank_1\\ASCEND_PROFILER_OUTPUT\\mindstudio_insight_data.db");
#else
    std::string dbPath = FileUtil::GetDbPath(
            TestSuit::GetSrcTestPath() + "test_data/test_rank_1/ASCEND_PROFILER_OUTPUT/trace_view.json", "1");
    EXPECT_EQ(dbPath, TestSuit::GetSrcTestPath() + "test_data/test_rank_1/ASCEND_PROFILER_OUTPUT/mindstudio_insight_data.db");
#endif
}

TEST(TestUtil, TestIdBuilder)
{
    int id2 = IdBuilder::EventIdBuilder().Build();
    int id3 = IdBuilder::RequestIdBuilder().Build();
    int id4 = IdBuilder::SessionIdBuilder().Build();
    EXPECT_EQ(id2, 0);
    EXPECT_EQ(id3, 0);
    EXPECT_EQ(id4, 0);
}

TEST(TestUtil, GetFileId)
{
    EXPECT_EQ(FileUtil::GetSingleFileIdWithDb("test"), "test_mindstudio_insight_data.db");
}

TEST(TestUtil, TestGetFileSizeNullFileName)
{
    auto res = FileUtil::GetFileSize(nullptr);
    EXPECT_EQ(res, 0);
}

TEST(TestUtil, TestIsAbsolutePathEmtpyPath)
{
    EXPECT_EQ(FileUtil::IsAbsolutePath(""), false);
}

TEST(TestUtil, CheckDirAccessSuccessWhenFileExist)
{
    std::ofstream file(".//example.txt");
    file.close();
    EXPECT_EQ(FileUtil::CheckDirAccess(".//example.txt"), true);
    EXPECT_EQ(std::remove(".//example.txt"), 0);
}
 
TEST(TestUtil, CheckDirAccessFailedWhenFileIsNotExist)
{
    EXPECT_EQ(FileUtil::CheckDirAccess("./test1.text"), false);
}
 
TEST(TestUtil, CheckFilePathLengthFailedWhenFilePathIsTooLong)
{
#ifdef _WIN32
    std::string filePath(MAX_PATH, 'a');
    EXPECT_EQ(FileUtil::CheckFilePathLength(filePath), false);
#else
    std::string filePath(PATH_MAX, 'a');
    EXPECT_EQ(FileUtil::CheckFilePathLength(filePath), false);
#endif
}
 
TEST(TestUtil, CheckFilePathLengthSuccess)
{
#ifdef _WIN32
    std::string filePath("test11");
    EXPECT_EQ(FileUtil::CheckFilePathLength(filePath), true);
#else
    std::string filePath("test111");
    EXPECT_EQ(FileUtil::CheckFilePathLength(filePath), true);
#endif
}
 
TEST(TestUtil, CheckFilePathExistSuccessWhenFileIsExist)
{
    std::ofstream file(".//example.txt");
    file.close();
    EXPECT_EQ(FileUtil::CheckFilePathExist(".//example.txt"), true);
    EXPECT_EQ(std::remove(".//example.txt"), 0);
}
 
TEST(TestUtil, CheckFilePathExistFailedWhenFileIsNotExist)
{
    EXPECT_EQ(FileUtil::CheckFilePathExist(".//example_no_exist.txt"), false);
}
 
TEST(TestUtil, IsAbsolutePathFailedWhenPathIsRelativePath)
{
#ifdef _WIN32
    EXPECT_EQ(FileUtil::IsAbsolutePath("\\dbox\\example_no_exist.txt"), false);
    EXPECT_EQ(FileUtil::IsAbsolutePath("a"), false);
#else
    EXPECT_EQ(FileUtil::IsAbsolutePath("./home/test"), false);
#endif
}
 
TEST(TestUtil, IsAbsolutePathCheckSuccessWhenPathIsAbsPath)
{
#ifdef _WIN32
    EXPECT_EQ(FileUtil::IsAbsolutePath("D:\\dbox\\example_no_exist.txt"), true);
#else
    EXPECT_EQ(FileUtil::IsAbsolutePath("/root/home/test"), true);
#endif
}
 
TEST(TestUtil, GetAbsPathFailedWhenPathIsEmpty)
{
    EXPECT_EQ(FileUtil::GetAbsPath(""), "");
}
 
TEST(TestUtil, GetAbsPathSuccessWhenPathIsExist)
{
    std::ofstream file(".//example.txt");
    file.close();
    EXPECT_NE(FileUtil::GetAbsPath(".//example.txt"), "");
    EXPECT_EQ(std::remove(".//example.txt"), 0);
}
 
TEST(TestUtil, IsSoftLinkCheckFailedWhenPathIsExistAndIsNotSoftlink)
{
    std::ofstream file(".//example.txt");
    file.close();
    EXPECT_EQ(FileUtil::IsSoftLink(".//example.txt"), false);
    EXPECT_EQ(std::remove(".//example.txt"), 0);
}
 
TEST(TestUtil, IsSoftLinkCheckFailedWhenPathIsNotExist)
{
    EXPECT_EQ(FileUtil::IsSoftLink(".//example_bot_exist.txt"), false);
}
 
TEST(TestUtil, IsSoftLinkCheckSuccessWhenPathIsSoftlink)
{
    // 源文件路径
    const char* srcPath = ".//example.txt";
    // 链接文件路径
    const char* linkPath = ".//example_softlink.txt";
    std::ofstream file(srcPath);
    file.close();
#ifdef _WIN32
    // 创建软链接
    DWORD flags = SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;
    EXPECT_NE(CreateSymbolicLink(linkPath, srcPath, flags), 0);
    EXPECT_EQ(FileUtil::IsSoftLink(linkPath), true);
#else
    // 创建软链接
    EXPECT_EQ(symlink(srcPath, linkPath), 0);
    EXPECT_EQ(FileUtil::IsSoftLink(".//example_softlink.txt"), true);
#endif
    EXPECT_NE(unlink(linkPath), -1);
    EXPECT_EQ(std::remove(srcPath), 0);
}
 
TEST(TestUtil, CheckPathValidFailedWhenPathIsNotExist)
{
    EXPECT_EQ(FileUtil::CheckDirValid(".//example_bot_exist.txt"), false);
}
 
TEST_F(TestSuit, CheckPathValidFailedWhenPathIsEmpty)
{
    EXPECT_EQ(FileUtil::CheckDirValid(""), false);
}
 
TEST(TestUtil, CheckPathValidFailedWhenFileIsExistedButPathIsTooLong)
{
#ifdef _WIN32
    std::string filePath(MAX_PATH, 'a');
    EXPECT_EQ(FileUtil::CheckDirValid(filePath), false);
#else
    std::string filePath(PATH_MAX, 'a');
    EXPECT_EQ(FileUtil::CheckDirValid(filePath), false);
#endif
}
 
TEST(TestUtil, CheckPathValidFailedWhenFileExistInvalidChar)
{
    EXPECT_EQ(FileUtil::CheckDirValid("te\\nst.text"), false);
}
 
TEST(TestUtil, CheckPathValidFailedWhenFileIsSoftlink)
{
    // 源文件路径
    const char* srcPath = ".//example.txt";
    // 链接文件路径
    const char* linkPath = ".//example_softlink.txt";
    std::ofstream file(srcPath);
    file.close();
#ifdef _WIN32
    // 创建软链接
    DWORD flags = SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;
    EXPECT_NE(CreateSymbolicLink(linkPath, srcPath, flags), 0);
    EXPECT_EQ(FileUtil::CheckDirValid("te\\nst.text"), false);
#else
    // 创建软链接
    EXPECT_EQ(symlink(srcPath, linkPath), 0);
    EXPECT_EQ(FileUtil::CheckDirValid("te\\nst.text"), false);
#endif
    EXPECT_NE(unlink(linkPath), -1);
    EXPECT_EQ(std::remove(srcPath), 0);
}
 
TEST(TestUtil, CheckPathValidSuccessWhenFileIsExist)
{
    // 源文件路径
    const char* srcPath = ".//example.txt";
    std::ofstream file(srcPath);
    file.close();
    EXPECT_EQ(FileUtil::CheckDirValid(srcPath), true);
    EXPECT_EQ(std::remove(srcPath), 0);
}
 
TEST(TestUtil, CheckPathValidSuccessWhenFileIsExistAndPathIsInChinese)
{
#ifdef _WIN32
    const wchar_t* filePath = L".\\测试001.txt";
    HANDLE hFile = CreateFileW(filePath, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        std::cerr << "无法创建文件: " << GetLastError() << std::endl;
    }
    CloseHandle(hFile);
    EXPECT_EQ(FileUtil::CheckDirValid(".\\测试001.txt"), true);
    EXPECT_NE(DeleteFileW(filePath), 0);
#else
    // 源文件路径
    const char* srcPath = ".//测试001.txt";
    std::ofstream file(srcPath);
    file.close();
    EXPECT_EQ(FileUtil::CheckDirValid(srcPath), true);
    EXPECT_EQ(std::remove(srcPath), 0);
#endif
}
 
TEST(TestUtil, CheckFileSizeSuccessWhenFileIsEmptyAndPathIsInChinese)
{
#ifdef _WIN32
    const wchar_t* filePath = L".\\测试001.txt";
    HANDLE hFile = CreateFileW(filePath, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        std::cerr << "无法创建文件: " << GetLastError() << std::endl;
    }
    // 写入数据
    const char* data = "这是第一行\n这是第二行\n这是第三行\n";
    DWORD bytesWritten;
    if (!WriteFile(hFile, data, strlen(data), &bytesWritten, NULL)) {
        std::cerr << "无法写入文件: " << GetLastError() << std::endl;
        CloseHandle(hFile);
    }
    CloseHandle(hFile);
    EXPECT_EQ(FileUtil::CheckFileSize(".\\测试001.txt"), true);
    EXPECT_NE(DeleteFileW(filePath), 0);
#else
    // 源文件路径
    const char* srcPath = ".//测试001.txt";
    std::ofstream file(srcPath);
    if (file.is_open()) {
        file << "测试1" << std::endl;
        file << "测试2" << std::endl;
        file.close();
    }
    EXPECT_EQ(FileUtil::CheckDirValid(srcPath), true);
    EXPECT_EQ(std::remove(srcPath), 0);
#endif
}
 
TEST(TestUtil, CheckFileSizeFailedWhenFileIsExistButIsEmpty)
{
    // 源文件路径
    const char* srcPath = ".//example.txt";
    std::ofstream file(srcPath);
    file.close();
    EXPECT_EQ(FileUtil::CheckFileSize(srcPath), false);
    EXPECT_EQ(std::remove(srcPath), 0);
}

TEST(TestUtil, GetRealPathSuccessWhenFileIsExistAndIsNotEmpty)
{
    // 源文件路径
    const char* srcPath = ".//example.txt";
    std::ofstream file(srcPath);
    file.close();
    EXPECT_NE(FileUtil::GetRealPath(srcPath), "");
    EXPECT_EQ(std::remove(srcPath), 0);
}

TEST(TestUtil, GetRealPathFailedWhenFileIsNotExist)
{
#ifdef _WIN32
    std::string filePath = "D:\\test\\test1\\example.txt";
    EXPECT_EQ(FileUtil::GetRealPath(filePath), filePath);
#else
    std::string filePath = "D://test/test1/example.txt";
    EXPECT_EQ(FileUtil::GetRealPath(filePath), "");
#endif
}

TEST(TestUtil, ConvertToRealPath)
{
#ifdef  _WIN32
    return;
#else
    std::vector<std::string> paths = {""};
    std::string errMsg;
    bool suc = FileUtil::ConvertToRealPath(errMsg, paths);
    EXPECT_EQ(suc, false);
    EXPECT_EQ(errMsg, "is invalid path");
    paths[0] = "/etc/hosts";
    errMsg.clear();
    EXPECT_EQ(FileUtil::ConvertToRealPath(errMsg, paths), true);
    EXPECT_EQ(errMsg.empty(), true);
#endif
}

TEST(TestUitl, GetRelativePath)
{
    std::string path1 = "/etc/host/test";
    std::string path2 = "/etc/host";
    auto res = FileUtil::GetRelativePath(path1, path2);
    EXPECT_NE(res, nullptr);
    EXPECT_EQ(res->compare("test"), 0);
    res = FileUtil::GetRelativePath(path2, path1);
    EXPECT_EQ(res, nullptr);
}

TEST(TestUtil, GetRootPath)
{
    std::string path = "/etc/hosts";
    EXPECT_EQ(FileUtil::GetRootPath(path), "/");
    path = "hosts";
    EXPECT_EQ(FileUtil::GetRootPath(path), "");
}

TEST(TestUtil, FindIfDbTypeByRegex)
{
    auto testDbDir = TestSuit::GetSrcTestPath() + R"(test_data/full_db)";
    const std::string DB_REG =
            R"((msprof_[0-9]{1,16}|((ascend_pytorch_profiler)(_[0-9]{1,16}){0,1})|cluster_analysis)\.db$)";
    const std::string traceViewReg =
            R"((((trace_view|msprof(_slice_[0-9]{1,2})?_[0-9]{1,14})\.json)|)"
            R"((operator_memory|operator_memory(_slice_[0-9]{1,2})?_[0-9]{1,14})\.csv)$)";
    bool suc = FileUtil::FindIfDbTypeByRegex(testDbDir, std::regex(traceViewReg), std::regex(DB_REG));
    EXPECT_EQ(suc, true);
}

TEST(TestUtil, CopyFileByPath)
{
    std::string sourcePath = "CopyFileByPathTest.tmp";
    std::ofstream sourceFile(sourcePath);
    EXPECT_TRUE(sourceFile.is_open());
    sourceFile.close();
    std::string targetPath = "./CopyFileByPathTest.copy";
    EXPECT_TRUE(FileUtil::CopyFileByPath(sourcePath, targetPath));

    // remove file
    std::remove(sourcePath.c_str());
    std::remove(targetPath.c_str());
}

TEST(TestUtil, TestSplitFilePathSuccess)
{
#ifdef __WIN32
    std::string dbPath1 = R"(D:\GUI_TEST_DATA\deepseek_32B\actor worker\ma-job_ascend_pt\ASCEND_PROFILER_OUTPUT\)";
#else
    std::string dbPath1 = "D:/GUI_TEST_DATA/deepseek_32B/actor worker/ma-job_ascend_pt/ASCEND_PROFILER_OUTPUT/";
#endif
    auto result1 = FileUtil::SplitFilePath(dbPath1);
    std::vector<std::string> expected1 = { "D:", "GUI_TEST_DATA", "deepseek_32B",
        "actor worker", "ma-job_ascend_pt", "ASCEND_PROFILER_OUTPUT" };
    EXPECT_EQ(result1, expected1);
}

TEST(TestUtil, SplicePath)
{
    EXPECT_EQ("/home/user/test", FileUtil::SplicePath("/home", "user", "test"));
}

TEST(TestUtil, StemFile)
{
    EXPECT_EQ(FileUtil::StemFile("test.excel"), "test");
    EXPECT_EQ(FileUtil::StemFile("/home/user/test.tar"), "test");
    EXPECT_EQ(FileUtil::StemFile("test_excel"), "test_excel");
    EXPECT_EQ(FileUtil::StemFile("test.tar.gz"), "test");
}

// ============================================================================
// Windows Long Path Support Tests
// ============================================================================

#ifdef _WIN32
TEST(TestUtil, ConvertToLongPath_EmptyPath)
{
    std::string emptyPath;
    std::string result = FileUtil::ConvertToLongPath(emptyPath);
    EXPECT_EQ(result, "");
}

TEST(TestUtil, ConvertToLongPath_AlreadyHasPrefix)
{
    std::string path = "\\\\?\\C:\\Users\\test.txt";
    std::string result = FileUtil::ConvertToLongPath(path);
    EXPECT_EQ(result, "\\\\?\\C:\\Users\\test.txt");
}

TEST(TestUtil, ConvertToLongPath_AbsolutePath)
{
    std::string path = "C:\\Users\\test.txt";
    std::string result = FileUtil::ConvertToLongPath(path);
    EXPECT_EQ(result, "\\\\?\\C:\\Users\\test.txt");
}

TEST(TestUtil, ConvertToLongPath_AbsolutePathDifferentDrive)
{
    std::string path = "D:\\Data\\file.txt";
    std::string result = FileUtil::ConvertToLongPath(path);
    EXPECT_EQ(result, "\\\\?\\D:\\Data\\file.txt");
}

TEST(TestUtil, ConvertToLongPath_UNCPath)
{
    std::string path = "\\\\server\\share\\file.txt";
    std::string result = FileUtil::ConvertToLongPath(path);
    EXPECT_EQ(result, "\\\\?\\UNC\\server\\share\\file.txt");
}

TEST(TestUtil, ConvertToLongPath_UNCPathDeep)
{
    std::string path = "\\\\server\\share\\folder1\\folder2\\file.txt";
    std::string result = FileUtil::ConvertToLongPath(path);
    EXPECT_EQ(result, "\\\\?\\UNC\\server\\share\\folder1\\folder2\\file.txt");
}

TEST(TestUtil, ConvertToLongPath_RelativePath)
{
    std::string path = "relative\\path\\file.txt";
    std::string result = FileUtil::ConvertToLongPath(path);
    // Relative paths should remain unchanged (not get \\?\ prefix)
    EXPECT_EQ(result, "relative\\path\\file.txt");
}

TEST(TestUtil, ConvertToLongPathW_EmptyPath)
{
    std::wstring result = FileUtil::ConvertToLongPathW("");
    EXPECT_TRUE(result.empty());
}

TEST(TestUtil, ConvertToLongPathW_AbsolutePath)
{
    std::wstring result = FileUtil::ConvertToLongPathW("C:\\Users\\test.txt");
    std::wstring expected = L"\\\\?\\C:\\Users\\test.txt";
    EXPECT_EQ(result, expected);
}

TEST(TestUtil, ConvertToLongPathW_UNCPath)
{
    std::wstring result = FileUtil::ConvertToLongPathW("\\\\server\\share\\file.txt");
    std::wstring expected = L"\\\\?\\UNC\\server\\share\\file.txt";
    EXPECT_EQ(result, expected);
}

TEST(TestUtil, CheckFilePathLength_ShortPath)
{
    std::string shortPath = "C:\\Users\\test\\file.txt";
    EXPECT_TRUE(FileUtil::CheckFilePathLength(shortPath));
}

TEST(TestUtil, CheckFilePathLength_LongPathUnderLimit)
{
    // Create a path that's longer than MAX_PATH (260) but under 32767
    std::string longPath = "C:\\";
    for (int i = 0; i < 100; i++) {
        longPath += "folder" + std::to_string(i) + "\\";
    }
    longPath += "file.txt";
    // Should still be under 32767 limit
    EXPECT_TRUE(FileUtil::CheckFilePathLength(longPath));
}

TEST(TestUtil, CheckFilePathLength_ExceedsLimit)
{
    // Create a path that exceeds 32767 characters
    std::string veryLongPath = "C:\\";
    while (veryLongPath.length() < 32768) {
        veryLongPath += "a\\";
    }
    EXPECT_FALSE(FileUtil::CheckFilePathLength(veryLongPath));
}

TEST(TestUtil, CheckFilePathLength_ExactlyAtLimit)
{
    // Create a path exactly at the limit (32767)
    std::string path = "C:\\";
    while (path.length() < 32766) {
        path += "a";
    }
    EXPECT_TRUE(FileUtil::CheckFilePathLength(path));
}

TEST(TestUtil, GetFilePathLengthLimit_Windows)
{
    uint32_t limit = FileUtil::GetFilePathLengthLimit();
    EXPECT_EQ(limit, 32767);
}

TEST(TestUtil, LongPathFileOperations_CreateAndRead)
{
    // Create a directory structure with long path
    std::string basePath = "C:\\TempLongPathTest_";
    basePath += std::to_string(GetTickCount());

    // Create deep directory structure
    std::string longPath = basePath;
    for (int i = 0; i < 50; i++) {
        longPath += "\\folder" + std::to_string(i);
    }

    // Create directories (using wide character API)
    std::wstring wLongPath = FileUtil::ConvertToLongPathW(longPath);
    EXPECT_TRUE(CreateDirectoryW(wLongPath.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS);

    // Create a file
    std::string filePath = longPath + "\\test_file.txt";
    std::wstring wFilePath = FileUtil::ConvertToLongPathW(filePath);

    HANDLE hFile = CreateFileW(wFilePath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
    EXPECT_NE(hFile, INVALID_HANDLE_VALUE);
    if (hFile != INVALID_HANDLE_VALUE) {
        const char* data = "Test data for long path";
        DWORD written;
        WriteFile(hFile, data, static_cast<DWORD>(strlen(data)), &written, nullptr);
        CloseHandle(hFile);

        // Test file exists
        EXPECT_TRUE(FileUtil::IsFilePathExist(filePath));

        // Test file size
        EXPECT_TRUE(FileUtil::CheckFileSize(filePath, true));

        // Clean up
        std::wstring wDeletePath = FileUtil::ConvertToLongPathW(filePath);
        DeleteFileW(wDeletePath.c_str());
    }

    // Clean up directories (reverse order)
    for (int i = 49; i >= 0; i--) {
        std::string dirPath = basePath;
        for (int j = 0; j <= i; j++) {
            dirPath += "\\folder" + std::to_string(j);
        }
        std::wstring wDirPath = FileUtil::ConvertToLongPathW(dirPath);
        RemoveDirectoryW(wDirPath.c_str());
    }
    RemoveDirectoryW(FileUtil::ConvertToLongPathW(basePath).c_str());
}

TEST(TestUtil, LongPath_FindFolders)
{
    // Create a base directory
    std::string basePath = "C:\\TempFindFoldersTest_";
    basePath += std::to_string(GetTickCount());

    std::wstring wBasePath = FileUtil::ConvertToLongPathW(basePath);
    CreateDirectoryW(wBasePath.c_str(), nullptr);

    // Create deep directory structure
    std::string deepPath = basePath;
    for (int i = 0; i < 30; i++) {
        deepPath += "\\deep" + std::to_string(i);
    }

    std::wstring wDeepPath = FileUtil::ConvertToLongPathW(deepPath);
    CreateDirectoryW(wDeepPath.c_str(), nullptr);

    // Create some test files
    std::string file1 = deepPath + "\\test1.txt";
    std::string file2 = deepPath + "\\test2.txt";

    HANDLE hFile1 = CreateFileW(FileUtil::ConvertToLongPathW(file1).c_str(),
                                GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    HANDLE hFile2 = CreateFileW(FileUtil::ConvertToLongPathW(file2).c_str(),
                                GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

    if (hFile1 != INVALID_HANDLE_VALUE) CloseHandle(hFile1);
    if (hFile2 != INVALID_HANDLE_VALUE) CloseHandle(hFile2);

    // Test FindFolders with long path
    std::vector<std::string> folders, files;
    bool result = FileUtil::FindFolders(deepPath, folders, files);

    EXPECT_TRUE(result);
    EXPECT_GT(files.size(), 0);

    // Clean up
    DeleteFileW(FileUtil::ConvertToLongPathW(file1).c_str());
    DeleteFileW(FileUtil::ConvertToLongPathW(file2).c_str());
    RemoveDirectoryW(wDeepPath.c_str());
    RemoveDirectoryW(wBasePath.c_str());
}

TEST(TestUtil, FindFolders_NoEmptyStringsInResult)
{
    // Test that FindFolders doesn't return empty strings in folders/files
    // This was a bug where certain system entries could become empty strings
    std::string testDrive = "C:\\";  // Use root directory which may have various system entries

    std::vector<std::string> folders, files;
    bool result = FileUtil::FindFolders(testDrive, folders, files);

    // Check that no empty strings are in the results
    for (const auto& folder : folders) {
        EXPECT_FALSE(folder.empty()) << "Found empty string in folders";
    }
    for (const auto& file : files) {
        EXPECT_FALSE(file.empty()) << "Found empty string in files";
    }

    // Verify no "." or ".." entries
    EXPECT_EQ(std::find(folders.begin(), folders.end(), "."), folders.end());
    EXPECT_EQ(std::find(folders.begin(), folders.end(), ".."), folders.end());
    EXPECT_EQ(std::find(files.begin(), files.end(), "."), files.end());
    EXPECT_EQ(std::find(files.begin(), files.end(), ".."), files.end());
}

#else
// Non-Windows tests for long path support

TEST(TestUtil, GetFilePathLengthLimit_NonWindows)
{
    uint32_t limit = FileUtil::GetFilePathLengthLimit();
    EXPECT_EQ(limit, PATH_MAX);
}

TEST(TestUtil, CheckFilePathLength_LongPathNonWindows)
{
    // Create a path under PATH_MAX
    std::string path = "/tmp/";
    for (int i = 0; i < 100; i++) {
        path += "folder" + std::to_string(i) + "/";
    }
    path += "file.txt";

    // If path is under PATH_MAX, should pass
    if (path.length() < PATH_MAX) {
        EXPECT_TRUE(FileUtil::CheckFilePathLength(path));
    }
}

TEST(TestUtil, CheckFilePathLength_ExceedsLimitNonWindows)
{
    // Create a path that exceeds PATH_MAX
    std::string path = "/tmp/";
    while (path.length() < PATH_MAX + 1) {
        path += "a/";
    }
    EXPECT_FALSE(FileUtil::CheckFilePathLength(path));
}

#endif // _WIN32