from include.Field import Field, FieldDefinitions


class Fields(FieldDefinitions):
    time = Field(isSelectable=False, isDiscrete=False, label="execution time (ms)")
    algorithm = Field(isSelectable=True, isDiscrete=True, label="Algorithm")
    numObjects = Field(
        isSelectable=True, isDiscrete=False, label=r"$N_O$ (number of objects)"
    )
    numStakeholders = Field(
        isSelectable=True, isDiscrete=False, label=r"$N_S$ (number of stakeholders)"
    )
    matrixSize = Field(
        isSelectable=True, isDiscrete=False, label=r"$N_O \cdot N_S$ (matrix size)"
    )
    numInterests = Field(isSelectable=True, isDiscrete=False, label="N interests")
    numInterestsPerStakeholder = Field(
        isSelectable=True, isDiscrete=False, label="num interests per stakeholder"
    )
    objectStakeholderRatio = Field(
        isSelectable=True, isDiscrete=False, label="N objects / M stakeholders"
    )
    ratingDistribution = Field(
        isSelectable=True, isDiscrete=True, label="rating distribution"
    )
    ratingQuantization = Field(
        isSelectable=True, isDiscrete=False, label="rating Quantization"
    )
    numInterestsRangeMin = Field(
        isSelectable=True, isDiscrete=False, label="min number of interests (%)"
    )
    numInterestsRangeMax = Field(
        isSelectable=True, isDiscrete=False, label="max number of interests (%)"
    )
    numInterestsDistribution = Field(
        isSelectable=True, isDiscrete=True, label="number of interests distribution"
    )
    interestDistribution = Field(
        isSelectable=True, isDiscrete=False, label="interest distribution"
    )
    interestRatingCorrelation = Field(
        isSelectable=True, isDiscrete=False, label="interest rating correlation"
    )
