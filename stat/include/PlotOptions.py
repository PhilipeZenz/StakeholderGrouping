import re
from collections.abc import Callable
from dataclasses import dataclass, field

import pandas as pd
from include.Field import Field


@dataclass
class PlotOptions:
    title: str
    xAxis: Field
    yAxis: Field
    group: Field
    printGraph: bool = True
    printPercentileBand: bool = True
    bandLowerPercentile: float = 0.05
    bandUpperPercentile: float = 0.95
    printScatterPlot: bool = False
    printXAxisTicks: bool = True
    xAxisScale: str = "linear"
    yAxisScale: str = "linear"
    filter: Callable[[pd.DataFrame], pd.Series] = lambda d: pd.Series(
        True, index=d.index
    )
    appliesForRegex: re.Pattern | None = None
    printFields: list[Field] = field(default_factory=list)
