namespace Advaken.Core;
public sealed record ValidationIssue(string Code,string Message);
public sealed record ValidationResult(IReadOnlyList<ValidationIssue> Issues){public bool IsValid=>Issues.Count==0;}
public static class ProjectValidator {
 public static ValidationResult Validate(string projectRoot){
  var issues=new List<ValidationIssue>(); var root=Path.GetFullPath(projectRoot); var mp=Path.Combine(root,"project.advaken");
  if(!File.Exists(mp)){issues.Add(new("manifest.missing","Missing project.advaken"));return new(issues);}
  ProjectManifest m; try{m=ProjectManifest.Load(mp);}catch(Exception ex){issues.Add(new("manifest.invalid",ex.Message));return new(issues);}
  if(string.IsNullOrWhiteSpace(m.Name))issues.Add(new("manifest.name","Project name required."));
  if(!System.Text.RegularExpressions.Regex.IsMatch(m.PackageName,@"^[a-z][a-z0-9_]*(\.[a-z][a-z0-9_]*)+$"))issues.Add(new("manifest.package","Invalid package name."));
  if(m.MinSdk<26)issues.Add(new("manifest.minSdk","minSdk must be 26+"));
  if(m.TargetSdk<m.MinSdk)issues.Add(new("manifest.targetSdk","targetSdk below minSdk"));
  foreach(var d in new[]{"scenes","scripts"})if(!Directory.Exists(Path.Combine(root,d)))issues.Add(new("directory.missing",$"Missing {d}/"));
  Check(root,m.EntryScene,"entryScene",issues); if(!string.IsNullOrWhiteSpace(m.Icon))Check(root,m.Icon,"icon",issues);
  return new(issues);
 }
 static void Check(string root,string rel,string field,List<ValidationIssue> issues){
  if(string.IsNullOrWhiteSpace(rel)||Path.IsPathRooted(rel)){issues.Add(new("path.invalid",field+" must be relative"));return;}
  var full=Path.GetFullPath(Path.Combine(root,rel)); var prefix=root.TrimEnd(Path.DirectorySeparatorChar)+Path.DirectorySeparatorChar;
  if(!full.StartsWith(prefix,StringComparison.Ordinal)){issues.Add(new("path.escape",field+" escapes project root"));return;}
  if(!File.Exists(full))issues.Add(new("file.missing","Missing "+field+": "+rel));
 }
}