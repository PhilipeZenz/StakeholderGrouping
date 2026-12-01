# Creates the statistics defined in /definitions/plots
# for all CSV files in results/raw.
#
# You need pandas and matplotlib
#
# python -m pip install pandas matplotlib
#

from pathlib import Path

import pandas as pd
from definitions.Plots import Plots
from include.createPlot import createPlot

scriptDir = Path(__file__).parent
rawDirectory = scriptDir / ".." / "results" / "raw"
statDirectory = scriptDir / ".." / "results" / "stat"

statDirectory.mkdir(parents=True, exist_ok=True)

for file in rawDirectory.glob("*.csv"):
    data = pd.read_csv(file, sep="\t")
    for name, options in Plots.items():
        if options.appliesForRegex != None and not options.appliesForRegex.search(
            file.name
        ):
            continue

        outFile = statDirectory / f"{file.stem}-{name}.png"
        created = createPlot(data, options, outFile)
        if created == True:
            print(f"{file.name} => {outFile.name}")
        else:
            print(f"{file.name} => no plottable data ({options.title})")
