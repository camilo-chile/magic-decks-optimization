"""Cards whose copies all play in another deck (the function of sync.py)."""
import check_verdicts as cv
LISTS={s:cv.read_list(cv.paths(s)["list"])[1] for s in cv.SLUGS}
def taken(slug):
    """{card: decks that play every copy the owner has} for the cards this deck cannot get (Spanish copies only for the Spanish deck)."""
    out={}
    for c in cv.read_json(cv.paths(slug)["pool"])["cards"]:
        if c.get("basic"): continue
        k=cv.key(c["name"]); have=c["by_language"].get("es",0) if slug=="spanish-deck" else sum(c["by_language"].values()); use=[t for t in LISTS if t!=slug and LISTS[t].get(k)]
        if use and len(use)>=have: out[k]=use
    return out
