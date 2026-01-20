/*
 * -------------------------------------------------------------------------
 * This file is part of the MindStudio project.
 * Copyright (c) 2026 Huawei Technologies Co.,Ltd.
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

import React, { useMemo, useRef, useEffect } from 'react';
import { MIChart, type ChartsHandle } from '@insight/lib/components';
import type { EChartsOption } from 'echarts';
import { observer } from 'mobx-react';
import { type Theme, useTheme } from '@emotion/react';
import { debounce, type DebouncedFunc } from 'lodash';

/** 时间范围 */
type Range = [number, number];

type DataZoomItem = {
    batch?: DataZoomItem[];
    dataZoomId?: string;
    end?: number;
    start?: number;
    type?: string;
};

/** 组件 Props */
type DataZoomProps = {
    dataSource: Array<[number, number]>; // 缩略图趋势数据源
    minTime: number; // 时间范围最小值
    maxTime: number; // 时间范围最大值
    width?: string | number; // chart 宽度
    dataZoomHeight?: number; // dataZoom 高度
    offsetLeft?: number; // dataZoom 左侧偏移量(与独立的主图左对齐)
    offsetRight?: number; // dataZoom 右侧偏移量(与独立的主图右对齐)
    selectedZoomChange?: (range: Range) => void; // dataZoom 选中范围改变回调
};

type GetOptionParams = {
    dataSource: Array<[number, number]>;
    isDataZoom: boolean;
    height?: number;
    dataZoomHeight?: number;
    offsetLeft?: number;
    offsetRight?: number;
    minTime: number;
    maxTime: number;
    theme: Theme;
};

const DATA_ZOOM_HEIGHT = 30; // dataZoom默认高度
const DATA_ZOOM_OFFSET = 6; // dataZoom偏移量（顶部滑块的高度）
const BASE_TIME = 1000 * 1000;

function getOptions({ dataSource, minTime, maxTime, isDataZoom, dataZoomHeight, offsetLeft, offsetRight, theme }: GetOptionParams): EChartsOption {
    const options = {
        animation: false,
        grid: {
            left: offsetLeft ?? 0,
            right: offsetRight ?? 0,
            top: 0,
            bottom: 0,
        },
        xAxis: {
            type: 'value',
            boundaryGap: false,
            min: minTime,
            max: maxTime,
            axisLine: { show: false },
            axisTick: { show: false },
            axisLabel: { show: false },
            splitLine: { show: false },
        },
        series: [
            {
                type: 'line',
                color: 'rgba(24, 144, 255, 0.25)',
                symbol: 'none',
                lineStyle: isDataZoom ? { opacity: 0 } : { width: 1, color: '#516489' }, // 不显示主图线
                areaStyle: isDataZoom ? { opacity: 0 } : { color: theme.mode === 'dark' ? '#2A2F37' : '#D4E1FD' },
                data: dataSource,
            },
        ],
        dataZoom: isDataZoom
            ? [
                {
                    type: 'slider',
                    top: 0,
                    realtime: true,
                    xAxisIndex: 0,
                    showDataShadow: false,
                    height: dataZoomHeight ?? DATA_ZOOM_HEIGHT,
                    backgroundColor: 'transparent',
                    labelFormatter: (val: number) => `${(val / BASE_TIME).toFixed(3)}`,
                },
                {
                    type: 'inside',
                    xAxisIndex: 0,
                    realtime: true,
                },
            ]
            : undefined,
    } as EChartsOption;
    options.yAxis = {
        type: 'value',
        axisLine: { show: false },
        axisTick: { show: false },
        axisLabel: { show: false },
        splitLine: { show: false },
    };
    if (!isDataZoom) {
        let dataZoomYMin = Infinity;
        let dataZoomYMax = 0;
        dataSource.forEach(item => {
            if (item[1] < dataZoomYMin) {
                dataZoomYMin = item[1];
            }
            if (item[1] > dataZoomYMax) {
                dataZoomYMax = item[1];
            }
        });
        options.yAxis.min = dataZoomYMin;
        options.yAxis.max = dataZoomYMax;
    }
    return options;
}

const MemoryDataZoom = observer(
    ({
        width,
        dataZoomHeight,
        offsetLeft,
        offsetRight,
        dataSource,
        minTime,
        maxTime,
        selectedZoomChange,
    }: DataZoomProps): React.ReactElement => {
        const theme = useTheme();
        const chartRef = useRef<ChartsHandle | null>(null);
        const dataZoomRef = useRef<ChartsHandle | null>(null);
        const debounceRef = useRef<DebouncedFunc<(start: number, end: number, _minTime: number, _maxTime: number) => void> | null>(null);

        if (selectedZoomChange && !debounceRef.current) {
            debounceRef.current = debounce(
                (start: number, end: number, _minTime: number, _maxTime: number) => {
                    const offsetTime = _maxTime - _minTime;
                    const startTime = _minTime + Math.floor(offsetTime * start / 100);
                    const endTime = _minTime + Math.floor(offsetTime * end / 100);
                    selectedZoomChange([startTime, endTime]);
                },
                200,
            );
        }

        /**
         * 趋势图配置项
         */
        const chartOptions: EChartsOption = useMemo(() => {
            return getOptions({ dataSource, minTime, maxTime, isDataZoom: false, height: 0, dataZoomHeight, offsetLeft, offsetRight, theme });
        }, [dataSource, dataZoomHeight, offsetLeft, offsetRight, maxTime, minTime, theme]);

        /**
         * 缩略图配置项
         */
        const dataZoomOptions: EChartsOption = useMemo(() => {
            return getOptions({ dataSource, minTime, maxTime, isDataZoom: true, height: 0, dataZoomHeight, offsetLeft, offsetRight, theme });
        }, [dataSource, dataZoomHeight, offsetLeft, offsetRight, maxTime, minTime, theme]);

        useEffect(() => {
            const chartInstance = dataZoomRef.current?.getInstance();

            if (!chartInstance || !selectedZoomChange) return;

            const handleDataZoom = (params: any): void => {
                const { start, end, batch } = params as DataZoomItem;
                const batchItem = batch?.[0];
                const _start = batchItem?.start ?? start;
                const _end = batchItem?.end ?? end;
                if (_start === undefined || _end === undefined) return;
                debounceRef.current?.(_start, _end, minTime as number, maxTime as number);
            };

            chartInstance.off('dataZoom');
            chartInstance.on('dataZoom', handleDataZoom);

            return (): void => {
                chartInstance.off('dataZoom');
            };
        }, [dataZoomRef.current, debounceRef.current, minTime, maxTime, dataSource]);

        useEffect(() => {
            return (): void => {
                debounceRef.current?.cancel();
                debounceRef.current = null;
            };
        }, []);

        return (
            dataSource.length > 0
                ? <div style={{ position: 'relative' }}>
                    <div style={{ position: 'absolute', bottom: 0, left: 0 }}>
                        <MIChart
                            ref={chartRef}
                            options={chartOptions}
                            width={typeof width === 'number' ? `${width}px` : width ?? '100%'}
                            height={`${(dataZoomHeight ?? DATA_ZOOM_HEIGHT)}px`}
                        />
                    </div>
                    <MIChart
                        ref={dataZoomRef}
                        options={dataZoomOptions}
                        width={typeof width === 'number' ? `${width}px` : width ?? '100%'}
                        height={`${(dataZoomHeight ?? DATA_ZOOM_HEIGHT) + DATA_ZOOM_OFFSET}px`}
                    />
                </div>
                : <></>
        );
    },
);

export default MemoryDataZoom;
