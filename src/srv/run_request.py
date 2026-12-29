from pydantic import Field, BaseModel

from run_mode import RunMode
from file_text import MAX_TEXT_LENGTH


# what the page sends
class RunRequest(BaseModel):
    # the file which has main in it, already saved
    name: str
    input: str = Field(default="", max_length=MAX_TEXT_LENGTH)
    mode: RunMode = RunMode.INTERPRET
