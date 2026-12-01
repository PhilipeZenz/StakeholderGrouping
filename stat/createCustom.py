# Creates custom statistics, gets options from
# console input.
#
# You need pandas and matplotlib
#
# python -m pip install pandas matplotlib
#

from pathlib import Path

import pandas as pd
from definitions.Fields import Fields
from include.consoleHelper import chooseString
from include.createPlot import PlotOptions, createPlot
from include.Field import Field

scriptDir = Path(__file__).parent
rawDirectory = scriptDir / ".." / "results" / "raw"

files = list(rawDirectory.glob("*.csv"))
dataSet = chooseString("Dataset", files)

possibleXAxisFields = [
    field.name
    for field in Fields.__dict__.values()
    if isinstance(field, Field) and field.isSelectable
]
xAxisName = chooseString("X-Axis", possibleXAxisFields)
xAxis = getattr(Fields, xAxisName)

possibleGroupingFields = [
    field.name
    for field in Fields.__dict__.values()
    if isinstance(field, Field) and field.name != xAxisName and field.isSelectable
]
groupingName = chooseString("Grouping", possibleGroupingFields)
grouping = getattr(Fields, groupingName)


data = pd.read_csv(dataSet, sep="\t")

options = PlotOptions(
    title="Custom Plot",
    xAxis=xAxis,
    yAxis=Fields.time,
    group=grouping,
    printGraph=True,
    printPercentileBand=True,
    printScatterPlot=True,
    printXAxisTicks=True,
)

createPlot(data, options)
