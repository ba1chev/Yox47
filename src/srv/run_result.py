from pydantic import BaseModel


# what the page receives
class RunResult(BaseModel):
    output: str = ""
    error: str = ""
    # the place of the error in the code, if it is known
    file: str | None = None
    row: int | None = None
    column: int | None = None
    # nothing if the program did not start or was stopped
    exit_code: int | None = None
    # in milliseconds
    compile_time: int | None = None
    run_time: int | None = None
