from itertools import cycle
from pathlib import Path

import matplotlib.pyplot as plot
import matplotlib.transforms as mtransforms
import numpy as np
import pandas as pd
from include.PlotOptions import PlotOptions
from matplotlib import ticker
from matplotlib.offsetbox import AnchoredText

algorithmColors = {
    "BruteForce": "blue",
    "HungarianAlgorithm": "green",
    "ShortestSuccessivePath": "orange",
    "StakeholderGrouping": "red",
    "MatroidGreedy": "purple",
}


def createPlot(data: pd.DataFrame, options: PlotOptions, outFile: Path | None = None):

    figure, axes = plot.subplots(figsize=(10, 6))

    colorCycle = cycle(plot.rcParams["axes.prop_cycle"].by_key()["color"])

    groupedData = data[options.filter(data)].groupby(options.group.name)

    for idx, (group, dataGroup) in enumerate(groupedData):
        if options.group.name == "algorithm":
            color = algorithmColors[group]
        else:
            color = next(colorCycle)

        if options.printScatterPlot:
            axes.scatter(
                dataGroup[options.xAxis.name],
                dataGroup[options.yAxis.name],
                color=color,
                alpha=0.5,
                marker="s",
                s=1,
                linewidths=0,
            )

        if options.printGraph or options.printPercentileBand:
            groupedDataByX = dataGroup.groupby(options.xAxis.name)[options.yAxis.name]

            if len(groupedDataByX) <= 1:
                plot.close(figure)
                return False

            medians = groupedDataByX.median()

            if options.xAxis.isDiscrete:
                xValues = np.arange(len(medians))
            else:
                xValues = medians.index

            if options.printPercentileBand:
                lowerBounds = groupedDataByX.quantile(options.bandLowerPercentile)
                upperBounds = groupedDataByX.quantile(options.bandUpperPercentile)
                axes.fill_between(
                    xValues,
                    lowerBounds,
                    upperBounds,
                    color=color,
                    alpha=0.10,
                    label="_nolegend_",
                    edgecolor="none",
                    zorder=1,
                )

                axes.plot(
                    xValues,
                    lowerBounds,
                    color=color,
                    linewidth=0.5,
                    linestyle=(0, (5, 10)),
                    label="_nolegend_",
                    zorder=2,
                )

                axes.plot(
                    xValues,
                    upperBounds,
                    color=color,
                    linewidth=0.5,
                    linestyle=(0, (5, 10)),
                    label="_nolegend_",
                    zorder=2,
                )

            if options.printGraph:
                axes.plot(
                    xValues,
                    medians.values,
                    color=color,
                    label=group,
                    linewidth=1.5,
                    linestyle=(idx, (0.1, len(groupedData) - 0.1)),
                    dash_capstyle="round",
                    zorder=2,
                )

            if options.printXAxisTicks:
                transform = mtransforms.offset_copy(
                    axes.transData, fig=figure, x=0, y=-20, units="dots"
                )
                axes.plot(
                    medians.index,
                    np.zeros_like(medians.index),
                    linestyle="None",
                    marker="^",
                    markersize=3,
                    color="black",
                    label="_nolegend_",
                    zorder=3,
                    transform=transform,
                )

            if options.xAxis.isDiscrete:
                axes.set_xticks(xValues)
                axes.set_xticklabels(medians.index)

    legend = axes.legend(title=options.group.label, fontsize=8)

    if len(options.printFields) > 0:
        figure.canvas.draw()
        infos = []
        for printField in options.printFields:
            uniqueValues = data[printField.name].unique()
            if printField.isDiscrete:
                infos.append(f"{printField.label}: {', '.join(uniqueValues)}")
            elif uniqueValues.min() == uniqueValues.max():
                infos.append(f"{printField.label} = {uniqueValues.min()}")
            else:
                infos.append(
                    f"{printField.label} between {uniqueValues.min()} and {uniqueValues.max()}"
                )

        legend_bbox = legend.get_window_extent(renderer=figure.canvas.get_renderer())

        legend_bbox = legend_bbox.transformed(axes.transAxes.inverted())

        textbox = AnchoredText(
            "\n".join(infos),
            loc="upper left",
            prop={"size": 8},
            frameon=True,
            borderpad=0,
            bbox_to_anchor=(legend_bbox.x0, legend_bbox.y0 - 0.01),
            bbox_transform=axes.transAxes,
        )

        textbox.patch.set_facecolor("white")
        textbox.patch.set_edgecolor("darkgray")
        textbox.patch.set_linewidth(1.0)
        textbox.patch.set_boxstyle("round,pad=0.2")
        textbox.patch.set_alpha(0.95)

        axes.add_artist(textbox)

    if not options.xAxis.isDiscrete:
        if options.xAxisScale == "linear":
            axes.set_xscale("linear")
        elif options.xAxisScale == "log2":
            axes.set_xscale("log", base=2)

    if options.yAxisScale == "linear":
        axes.set_yscale("linear")
    elif options.yAxisScale == "log2":
        axes.set_yscale("log", base=2)

    axes.yaxis.set_major_formatter(
        ticker.FuncFormatter(lambda val, pos: f"{val / 1000:g}")
    )
    axes.tick_params(axis="both", labelsize=8)
    figure.suptitle(options.title, fontsize=14)
    if outFile != None:
        axes.set_title(f"{outFile.name}", fontsize=6)
    axes.set_xlabel(options.xAxis.label, fontsize=8)
    axes.set_ylabel(options.yAxis.label, fontsize=8)
    axes.grid(True, alpha=0.3)

    if outFile == None:
        plot.tight_layout()
        plot.show()
        plot.close(figure)
    else:
        plot.savefig(outFile, dpi=300, bbox_inches="tight")
        plot.close(figure)
        return True
