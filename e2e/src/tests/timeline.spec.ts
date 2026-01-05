/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */

import { test as baseTest, WebSocket } from '@playwright/test';
import { TimelinePage, FrameworkPage } from '@/page-object';
import { importData, setupWebSocketListener, waitForWebSocketEvent } from '@/utils';
import { FilePath } from '@/utils/constants';

interface TestFixtures {
    timelinePage: TimelinePage;
    ws: Promise<WebSocket>;
}
const test = baseTest.extend<TestFixtures>({
    timelinePage: async ({ page }, use) => {
        const timelinePage = new TimelinePage(page);
        await use(timelinePage);
    },
    ws: async ({ page }, use) => {
        const ws = setupWebSocketListener(page);
        await use(ws);
    },
});

// 定义测试数据集
const testDataCases = [
    { caseName: 'timeline1', dataFile: FilePath.TIMELINE1, expectTime: 10000 },
    { caseName: 'timeline2', dataFile: FilePath.TIMELINE2, expectTime: 10000 },
];

// 定义测试套件工厂函数
function defineDataTestSuite(testCase) {
    test.describe(testCase.caseName, () => {
        let allPagesSuccessRes;
        
        test.beforeEach(async ({ page }) => {
            // 设置WebSocket事件监听器
            allPagesSuccessRes = waitForWebSocketEvent(page, (res) => res?.event === 'allPagesSuccess');
            
            // 初始化页面框架
            const { loadingDialog } = new FrameworkPage(page);
            
            // 导航到首页并导入测试数据
            await page.goto('/');
            await importData(page, testCase.dataFile);
            
            // 模拟鼠标移动
            await page.mouse.move(0, 0);
            
            // 等待加载对话框消失
            if (await loadingDialog.count()) {
                await loadingDialog.waitFor({ state: 'detached' });
            }
        });

        // 定义测试用例
        test(testCase.caseName, async ({}) => {
            const timestamp1 = new Date().getTime();
            await allPagesSuccessRes;
            const timestamp2 = new Date().getTime();
            const time = timestamp2 - timestamp1;
            let res = false;
            if (time < testCase.expectTime * 1.15) {
                res = true;
            }
            
            console.log(`${testCase.caseName} ${time} ${res}`);
        });
    });
}

// 为每个测试用例创建测试套件
testDataCases.forEach(testCase => {
    defineDataTestSuite(testCase);
});