import os
import re
import posixpath
from pathlib import Path
from threading import BoundedSemaphore

from run_mode import RunMode
from run_result import RunResult
from run_request import RunRequest
from command_runner import CommandRunner


# build/yox47 in the project
YOX47 = Path(__file__).resolve().parent.parent.parent / "build" / "yox47"

# in seconds
MAX_RUN_TIME = 10
MAX_COMPILE_TIME = 20
# in bytes
MAX_MEMORY = 512 * 1024 * 1024
MAX_FILE_SIZE = 8 * 1024 * 1024

# all errors of the language end in this way
# the file is there only if it is not the started one
ERROR_PLACE = re.compile(r"(?: in \"([^\"]*)\")? at row (\d+), column (\d+)\s*$")


# runs one program written in Yox47
class ProgramRunner:
    # only a few programs at the same time, the others wait
    free_places = BoundedSemaphore(4)

    # the compiled program is written in the directory, the caller deletes it
    def __init__(self, request: RunRequest, code_file: Path, directory: Path) -> None:
        self.name = request.name
        self.mode = request.mode
        self.directory = directory
        self.code_file = code_file
        self.input_file = directory / "input"
        self.input_file.write_text(request.input, encoding="utf-8")
        self.result = RunResult()

    def run(self) -> RunResult:
        with self.free_places:
            if self.mode == RunMode.INTERPRET:
                self.execute([str(YOX47), str(self.code_file)])
            else:
                self.compile_and_execute()
        self.find_error_place()
        return self.result

    def compile_and_execute(self) -> None:
        program = str(self.directory / "program")
        compiled = CommandRunner([str(YOX47), "-c", str(self.code_file), program],
            self.directory, MAX_COMPILE_TIME).run(Path(os.devnull))
        self.result.compile_time = compiled.time
        if compiled.exit_code == 0:
            self.execute([program])
        else:
            self.result.error = compiled.error

    def execute(self, command: list[str]) -> None:
        limits = ["prlimit", f"--as={MAX_MEMORY}", f"--fsize={MAX_FILE_SIZE}", "--core=0"]
        # next to its code, so it can open the other files by their names
        finished = CommandRunner(limits + command,
            self.code_file.parent, MAX_RUN_TIME).run(self.input_file)
        self.result.output = finished.output
        self.result.error = finished.error
        self.result.run_time = finished.time
        self.result.exit_code = finished.exit_code

    def find_error_place(self) -> None:
        place = ERROR_PLACE.search(self.result.error)
        if not place:
            return
        # the name in the error is relative to the started file
        file = self.name
        if place.group(1):
            file = posixpath.normpath(
                posixpath.join(posixpath.dirname(self.name), place.group(1)))
        # the files from other places cannot be opened in the page
        if not file.startswith(("/", "../")):
            self.result.file = file
            self.result.row = int(place.group(2))
            self.result.column = int(place.group(3))
