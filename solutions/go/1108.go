// 1108. Defanging an IP Address
package sol

import "strings"

// defangIPaddr 把 IP 地址里的每个 "." 替换成 "[.]"。
func defangIPaddr(address string) string {
    return strings.Replace(address, ".", "[.]", -1)
}
