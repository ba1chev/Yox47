from pydantic import Field, BaseModel

from run_mode import RunMode


# in symbols, for the code and for the input
MAX_TEXT_LENGTH = 100_000


# what the page sends
class RunRequest(BaseModel):
    code: str = Field(max_length=MAX_TEXT_LENGTH)
    input: str = Field(default="", max_length=MAX_TEXT_LENGTH)
    mode: RunMode = RunMode.INTERPRET
