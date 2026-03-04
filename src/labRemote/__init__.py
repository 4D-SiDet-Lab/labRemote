import os
from importlib import resources
from ._labRemote import com, ec, ps, datasink, devcom, chiller
from ._labRemote import incrDebug
from ._labRemote import setLogLevel
from ._labRemote import loglevel_e
from .version import version as __version__

# Use importlib.resources to find the path to the 'share' directory 
# inside the labRemote package. 
# .files(__package__) returns a Traversable object (path-like).
try:
    resource_path = str(resources.files(__package__) / "share" / __package__)
    os.environ.setdefault("LABREMOTE_RESOURCE_DIR", resource_path)
except Exception:
    # Fallback for local development if package isn't fully 'installed'
    os.environ.setdefault("LABREMOTE_RESOURCE_DIR", "")

__all__ = [
    "com",
    "ec",
    "ps",
    "datasink",
    "devcom",
    "chiller",
    "incrDebug",
    "setLogLevel",
    "loglevel_e",
    "__version__",
]