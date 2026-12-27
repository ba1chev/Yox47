from pydantic import BaseModel


# what is left from one finished command
class CommandResult(BaseModel):
    output: str
    error: str
    # nothing if the command was stopped
    exit_code: int | None
    # in milliseconds
    time: int
