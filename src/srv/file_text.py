from pydantic import Field, BaseModel


# in symbols
MAX_TEXT_LENGTH = 100_000


# everything written in one file
class FileText(BaseModel):
    text: str = Field(max_length=MAX_TEXT_LENGTH)
