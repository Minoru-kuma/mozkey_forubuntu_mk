"""Run the checked-out Windows dependency installer from its src directory."""

import pathlib
import sys
import urllib.error
import urllib.request
import uuid


class FreshNinjaRelease(urllib.request.BaseHandler):
    def __init__(self, release_url):
        self.release_url = release_url

    def https_request(self, request):
        if request.full_url == self.release_url:
            # Ask GitHub for a fresh signed redirect to the same pinned asset.
            request.full_url += f"?ci_retry={uuid.uuid4().hex}"
        return request


def main():
    sys.path.insert(0, str(pathlib.Path("build_tools").resolve()))
    import update_deps

    try:
        return update_deps.main()
    except RuntimeError as exc:
        cause = exc.__cause__
        if not isinstance(cause, urllib.error.HTTPError) or cause.code != 618:
            raise
        for ninja in (update_deps.NINJA_WIN, update_deps.NINJA_WIN_ARM64):
            if str(exc).startswith(f"Failed to download {ninja.url}:"):
                break
        else:
            raise
        cause.close()

    print("Ninja release redirect expired. Retrying the pinned asset once.", flush=True)
    urllib.request.install_opener(urllib.request.build_opener(FreshNinjaRelease(ninja.url)))
    update_deps.main()


if __name__ == "__main__":
    main()
